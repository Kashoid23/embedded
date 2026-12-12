#ifndef BME_H
#define BME_H

#include <stdint.h>

#define BME_NO_DATA INT32_MIN

void BME_Init(void);
uint32_t BME_Read(void);

#endif /* BME_H */
