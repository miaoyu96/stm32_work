#ifndef __SERVO_H
#define __SERVO_H

#include "stm32f1xx_hal.h"
#include "main.h"

#define servo_tim htim2
#define servo_ch TIM_CHANNEL_1

void Servo_Init(void);

void Servo_SetTarget(uint16_t angle);

#endif