#ifndef __INPUT_H
#define __INPUT_H

#include "stm32f1xx_hal.h"
#include "main.h"


#define key_pin  GPIO_PIN_6
#define key_port GPIOA

#define ADC_handle hadc1



uint8_t Key_Scan(void);

void Input_Init(void);

void Input_Scan(void);

#endif