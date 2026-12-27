#include "Input.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "gpio.h"
#include "adc.h"


static uint32_t key_tick = 0;
static uint8_t key_last_state = 1;
static uint8_t key_now = 1;
static uint8_t key_buff = 0x00;
static uint8_t key_stable = 1;

uint8_t Key_Scan(void)
{
    key_buff = (key_buff << 1)|(HAL_GPIO_ReadPin(key_port, key_pin) == GPIO_PIN_SET ? 1 : 0);
    if((key_buff & 0x0F) == 0x00)
    {
        key_stable = 0;
    }
    else if((key_buff & 0x0F) == 0x0F)
    {
        key_stable = 1;
    }
    return key_stable;
}
void Input_Init(void)
{

}

static void MODE_Switch(uint8_t key_sta)
{
    key_now = key_sta;
    if(key_last_state == 1 && key_now == 0 )
    {

        if(sys_mode == MODE_IDLE)
        {
            sys_mode = MODE_MANUAL;
        }
        else if(sys_mode == MODE_MANUAL)
        {
            sys_mode = MODE_UART;
        }
        else if(sys_mode == MODE_UART)
        {
            sys_mode = MODE_IDLE;
        }        
    }
    key_last_state = key_now;   
}

void Input_Scan(void)
{
    HAL_ADC_Start(&ADC_handle);
    if(HAL_ADC_PollForConversion(&ADC_handle, 10) == HAL_OK)
    {
        uint16_t adc_raw = HAL_ADC_GetValue(&ADC_handle);
        angle_manual = (uint16_t)((uint32_t)adc_raw * 180/4095);
    }
    HAL_ADC_Stop(&ADC_handle);

}

void inputtask(void *argument)
{
    uint8_t last_sta = 1;
    for(;;)
    {
        uint8_t now_sta = Key_Scan();
        if(now_sta != last_sta)
        {
            last_sta = now_sta;
            MODE_Switch(now_sta);
        }
        Input_Scan();
        vTaskDelay(10);
    }
}