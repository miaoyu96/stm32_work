#ifndef __UART_H
#define __UART_H

#include "stm32f1xx_hal.h"
#include "main.h"

#define UART_handle huart1

extern uint8_t angle_uart;

void Uart_Init(void);

#endif