#include "Servo.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

static uint16_t servo_current = 90;
 uint16_t pulse_debug; 

void Servo_Init (void)
{
    HAL_TIM_PWM_Start(&servo_tim, servo_ch);
}

void Servo_SetTarget(uint16_t angle)
{

  if(angle >= 180)
  {
    angle = 180;
  }
  if(angle <= 0)
  {
    angle = 0;
  }
  servo_current = angle;

  uint16_t pulse = 500 + (angle *2000UL / 180);
  pulse_debug = pulse;
  __HAL_TIM_SET_COMPARE(&servo_tim, servo_ch, pulse);
}

void servotask(void *argument)
{
    for(;;)
    {
        switch (sys_mode)
        {
        case MODE_IDLE:
            angle_target = 90;
            break;
        
        case MODE_MANUAL:
            angle_target = angle_manual;
            break;

        case MODE_UART:
            angle_target = angle_uart;
            break;

        default:
            angle_target = 90;
            break;
        }
        Servo_SetTarget(angle_target);
        vTaskDelay(20);
    }
}