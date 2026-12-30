/* STM32F103C8T6 motor-control integration outline.
 * Configure PWM and encoder timers in CubeMX; confirm timer/channel mapping.
 * Use a motor driver. Never connect a DC motor directly to an MCU pin.
 */
#include "main.h"
#include <stdint.h>

extern TIM_HandleTypeDef htim2; /* example PWM timer */
extern TIM_HandleTypeDef htim3; /* configure as encoder interface if pin map allows */

static volatile uint16_t target_rpm = 100;
static int32_t integral = 0;
static uint16_t duty = 0;

static uint16_t clamp_u16(int32_t x, uint16_t lo, uint16_t hi){
    if(x < lo) return lo;
    if(x > hi) return hi;
    return (uint16_t)x;
}
int main(void){
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM2_Init();
    MX_TIM3_Init();
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
    HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_ALL);
    while(1){
        /* TODO: every fixed sample window:
         * 1) snapshot/reset encoder count safely.
         * 2) compute RPM using measured PPR and sample interval.
         * 3) error = target_rpm - measured_rpm.
         * 4) tune bounded PI gains; duty = clamp(Kp*error + Ki*integral).
         * 5) write compare register with duty.
         * Add emergency-stop and encoder-timeout handling before motor test.
         */
        (void)target_rpm; (void)integral; (void)duty;
        HAL_Delay(10);
    }
}
