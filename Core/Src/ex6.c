#include "ex6.h"

// Software timer variables
int timer0_counter = 0;
int timer0_flag = 0;
int TIMER_CYCLE = 10;


// Set software timer duration
void setTimer0(int duration)
{
    timer0_counter = duration / TIMER_CYCLE;
    timer0_flag = 0;
}

// Run software timer
void timer_run(void)
{
    if (timer0_counter > 0) {
        timer0_counter--;
        if (timer0_counter == 0) {
            timer0_flag = 1;
        }
    }
}

// Example: blink LED using software timer
void ex6_task(void)
{
    if (timer0_flag == 1) {
        HAL_GPIO_TogglePin(GPIOA, LED_RED_Pin);
        setTimer0(2000);
    }
}
