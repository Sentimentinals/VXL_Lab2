#include "ex6.h"

// Software timer variables
int timer0_counter = 0;
int timer0_flag = 0;
int TIMER_CYCLE = 10;

// Initialize exercise 6
void ex6_init(void)
{
    timer0_counter = 0;
    timer0_flag = 0;
    
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    setTimer0(1000);  // Start with 1 second timer
}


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

// Timer interrupt callback
void ex6_run(void)
{
    timer_run();
}

// Example: blink LED using software timer
void ex6_task(void)
{
    if (timer0_flag == 1) {
        HAL_GPIO_TogglePin(GPIOA, LED_RED_Pin);
        setTimer0(1000);  // Change from 2000ms to 1000ms for 1 second blinking
    }
}
