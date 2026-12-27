#include "LED.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

void LED_Refresh(uint8_t mode)
{
    static uint32_t led_tick = 0;
    switch (mode)
    {

    case MODE_IDLE://1Hz慢闪
        if(osKernelGetTickCount()-led_tick >= 1000)
        {
            led_tick = osKernelGetTickCount();
            HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        }
        break;

    case MODE_MANUAL://常亮
        HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
        break;
        
    case MODE_UART://5Hz快闪
        if(osKernelGetTickCount()-led_tick >= 200)
        {
            led_tick = osKernelGetTickCount();
            HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        }
        break;

    default:
        HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_RESET);
        break;
    }
}

void ledtask(void *argument)
{
    for(;;)
    {
        LED_Refresh(sys_mode);
        vTaskDelay(20);
    }
}