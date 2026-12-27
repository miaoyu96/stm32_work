#ifndef __LED_H
#define __LED_H

#include "stm32f1xx_hal.h"
#include "main.h"


#define LED_PIN GPIO_PIN_7
#define LED_PORT GPIOA

void LED_Refresh(uint8_t mode);

#endif