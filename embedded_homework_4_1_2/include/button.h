#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

void    Button_Init(void);
uint8_t Button_WasPressed(void);   // 1 рівно один раз на кожне натискання, інакше 0

#endif /* BUTTON_H */
