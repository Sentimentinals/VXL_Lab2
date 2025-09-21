#include "ex5.h"

int hour = 15, minute = 8, second = 50;
int led_buffer[4] = {0, 0, 0, 0};

static int timer_counter = 0;
static int index_led = 0;
static int timer_flag = 0;

// Initialize exercise 5: setup GPIO pins and variables
void ex5_init(void)
{
    timer_counter = 0;
    index_led = 0;
    
    updateClockBuffer();
    
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

// Update clock buffer with current time
void updateClockBuffer(void)
{
    led_buffer[0] = hour / 10;
    led_buffer[1] = hour % 10;
    led_buffer[2] = minute / 10;
    led_buffer[3] = minute % 10;
}

// Timer interrupt callback: count timer and set flag
void ex5_run(void)
{
    timer_counter++;
    
    if (timer_counter >= TIMER_250MS) {
        timer_counter = 0;
        timer_flag = 1;
    }
}

// Task function: handle clock display switching
void ex5_task(void)
{
    if (timer_flag) {
        timer_flag = 0;
        
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
        update7SEG(index_led);
        
        index_led++;
        if (index_led >= MAX_LED) {
            index_led = 0;
        }
    }
}
