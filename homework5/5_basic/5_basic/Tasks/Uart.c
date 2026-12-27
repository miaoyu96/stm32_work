#include "Uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "CRCs.h"

static uint8_t frame_buf[3];
osSemaphoreId_t uart_dma_sem;
static const osSemaphoreAttr_t uart_sem_attr =
{
  .name = "uart_dma_sem"
};

void Uart_Init(void)
{
    uart_dma_sem = osSemaphoreNew(1, 0, &uart_sem_attr);
    HAL_UART_Receive_DMA(&UART_handle, frame_buf, 3);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
   BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    if(huart->Instance == USART1)
    {
        osSemaphoreRelease(uart_dma_sem);
        HAL_UART_Receive_DMA(&UART_handle, frame_buf, 3);
    }
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

static void Uart_Parse(void)
{  
    if(frame_buf[0] == 0xA5 && CRC08_Verify(frame_buf, 3))
    {
        uint8_t ang = frame_buf[1];
        if(ang <= 180)
        {
            angle_uart = ang;
            HAL_UART_Transmit(&UART_handle, &angle_uart, 1, 50);
        }
    }
} 




void usartparsetask(void *argument)
{
    for(;;)
    {
        if(osSemaphoreAcquire(uart_dma_sem, osWaitForever) == osOK)
        {
            Uart_Parse();
        }
    }
}