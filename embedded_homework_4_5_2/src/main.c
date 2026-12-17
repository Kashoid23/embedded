#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "driver/gpio.h"
#include "driver/spi_slave.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// ---------- Піни (IO MUX піни контролера SPI2) ----------
#define PIN_MOSI    GPIO_NUM_11    // ← STM32 PA7
#define PIN_MISO    GPIO_NUM_13    // → STM32 PA6
#define PIN_SCLK    GPIO_NUM_12    // ← STM32 PA5
#define PIN_CS      GPIO_NUM_9    // ← STM32 PA8
#define SLAVE_HOST  SPI2_HOST

// ---------- Протокол (ТОЧНО як на STM32) ----------
#define FRAME_LEN     8
#define MAGIC_REQ     0xA5
#define MAGIC_RSP     0x5A
#define CMD_EXCHANGE  0x01
#define CMD_GET_DATA  0x02
#define DUMMY_MASTER  0xFF

static const char *TAG = "SPI_SLAVE";

// DMA вимагає буферів, вирівняних на 4 байти; static → внутрішня RAM
WORD_ALIGNED_ATTR static uint8_t tx_frame[FRAME_LEN];
WORD_ALIGNED_ATTR static uint8_t rx_frame[FRAME_LEN];

static uint32_t slave_counter = 0;

// ---------- Робота з кадром ----------
static uint8_t checksum(const uint8_t frame[])
{
    uint8_t sum = 0;
    for (int i = 0; i < FRAME_LEN - 1; i++)
    {
        sum ^= frame[i];
    }
    return sum;
}

static void put_u32(uint8_t frame[], uint32_t value)
{
    frame[3] = (uint8_t)(value >> 24);
    frame[4] = (uint8_t)(value >> 16);
    frame[5] = (uint8_t)(value >> 8);
    frame[6] = (uint8_t)(value);
}

static uint32_t get_u32(const uint8_t frame[])
{
    return ((uint32_t)frame[3] << 24) |
           ((uint32_t)frame[4] << 16) |
           ((uint32_t)frame[5] << 8)  |
            (uint32_t)frame[6];
}

static void build_frame(uint8_t frame[], uint8_t magic, uint8_t cmd,
                        uint8_t frame_seq, uint32_t value)
{
    frame[0] = magic;
    frame[1] = cmd;
    frame[2] = frame_seq;
    put_u32(frame, value);
    frame[7] = checksum(frame);
}

static bool frame_valid(const uint8_t frame[], uint8_t magic)
{
    return frame[0] == magic && frame[7] == checksum(frame);
}

// Чи це dummy-кадр від master (усі байти 0xFF)?
static bool is_dummy(const uint8_t frame[])
{
    for (int i = 0; i < FRAME_LEN; i++)
    {
        if (frame[i] != DUMMY_MASTER)
        {
            return false;
        }
    }
    return true;
}

// Кадр за замовчуванням — наш лічильник для EXCHANGE.
// Готуємо ЗАЗДАЛЕГІДЬ: під час транзакції змінити tx уже неможливо
static void prepare_default(void)
{
    build_frame(tx_frame, MAGIC_RSP, CMD_EXCHANGE, 0, slave_counter);
}

static void log_frame(const char *label, const uint8_t f[])
{
    ESP_LOGW(TAG, "%s %02X %02X %02X %02X %02X %02X %02X %02X",
             label, f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
}

// ---------- Ініціалізація SPI slave ----------
static void slave_init(void)
{
    spi_bus_config_t bus = {
        .mosi_io_num   = PIN_MOSI,
        .miso_io_num   = PIN_MISO,
        .sclk_io_num   = PIN_SCLK,
        .quadwp_io_num = -1,       // не використовуємо (лише для QSPI)
        .quadhd_io_num = -1,
    };

    spi_slave_interface_config_t slave = {
        .spics_io_num = PIN_CS,
        .flags        = 0,
        .queue_size   = 1,         // одна транзакція в черзі за раз
        .mode         = 0,         // CPOL=0, CPHA=0 — як на STM32
    };

    // CS підтягуємо до 3.3 V: поки STM32 у ресеті, лінія = 1 («не обрано»)
    gpio_set_pull_mode(PIN_CS, GPIO_PULLUP_ONLY);

    ESP_ERROR_CHECK(spi_slave_initialize(SLAVE_HOST, &bus, &slave, SPI_DMA_CH_AUTO));
}

// ---------- Головна програма ----------
void app_main(void)
{
    slave_init();
    prepare_default();
    ESP_LOGI(TAG, "ESP32 SPI SLAVE ready. Waiting for STM32 master...");

    while (1)
    {
        memset(rx_frame, 0, FRAME_LEN);

        spi_slave_transaction_t t = {0};
        t.length    = FRAME_LEN * 8;   // довжина в БІТАХ
        t.tx_buffer = tx_frame;        // що віддамо master'у
        t.rx_buffer = rx_frame;        // куди прийде кадр master'а

        // Ставимо транзакцію в чергу і чекаємо, поки master проведе кадр (CS ↓ … CS ↑).
        // Поки чекаємо — задача спить і не займає процесор
        esp_err_t err = spi_slave_transmit(SLAVE_HOST, &t, portMAX_DELAY);
        if (err != ESP_OK)
        {
            ESP_LOGE(TAG, "spi_slave_transmit: %s", esp_err_to_name(err));
            prepare_default();
            continue;
        }

        // trans_len — скільки біт реально пройшло, поки CS був низьким
        if (t.trans_len != FRAME_LEN * 8)
        {
            ESP_LOGW(TAG, "Short frame: %u bits", (unsigned)t.trans_len);
            prepare_default();
            continue;
        }

        if (is_dummy(rx_frame))
        {
            // Транзакція 2 з GET_DATA: master щойно забрав нашу відповідь
            ESP_LOGI(TAG, "[GET_DATA] response was read by master");
            prepare_default();
        }
        else if (!frame_valid(rx_frame, MAGIC_REQ))
        {
            log_frame("Bad frame:", rx_frame);
            prepare_default();
        }
        else if (rx_frame[1] == CMD_EXCHANGE)
        {
            // Повний дуплекс: master надіслав свій лічильник, ми одночасно — свій
            ESP_LOGI(TAG, "[EXCHANGE] seq=%u  RX master=%lu  |  TX slave=%lu",
                     rx_frame[2],
                     (unsigned long)get_u32(rx_frame),
                     (unsigned long)get_u32(tx_frame));
            slave_counter++;
            prepare_default();
        }
        else if (rx_frame[1] == CMD_GET_DATA)
        {
            // Готуємо відповідь — вона піде в НАСТУПНІЙ транзакції (dummy від master)
            uint32_t uptime_ms = (uint32_t)(esp_timer_get_time() / 1000);
            build_frame(tx_frame, MAGIC_RSP, CMD_GET_DATA, rx_frame[2], uptime_ms);
            ESP_LOGI(TAG, "[GET_DATA] seq=%u request -> prepared uptime=%lu ms",
                     rx_frame[2], (unsigned long)uptime_ms);
        }
        else
        {
            ESP_LOGW(TAG, "Unknown cmd 0x%02X", rx_frame[1]);
            prepare_default();
        }
    }
}
