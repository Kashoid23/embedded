################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/ds1307/ds1307_for_stm32_hal.c 

OBJS += \
./Core/Src/ds1307/ds1307_for_stm32_hal.o 

C_DEPS += \
./Core/Src/ds1307/ds1307_for_stm32_hal.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/ds1307/%.o Core/Src/ds1307/%.su Core/Src/ds1307/%.cyclo: ../Core/Src/ds1307/%.c Core/Src/ds1307/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F411xE -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-ds1307

clean-Core-2f-Src-2f-ds1307:
	-$(RM) ./Core/Src/ds1307/ds1307_for_stm32_hal.cyclo ./Core/Src/ds1307/ds1307_for_stm32_hal.d ./Core/Src/ds1307/ds1307_for_stm32_hal.o ./Core/Src/ds1307/ds1307_for_stm32_hal.su

.PHONY: clean-Core-2f-Src-2f-ds1307

