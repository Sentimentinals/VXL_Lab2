#include "ex5.h"

int hour = 15, minute = 59, second = 50;

static int timer_counter = 0;
static int led_timer = 0;
static int led_state = 0;

void ex5_init(void)
{
    timer_counter = 0;
    led_timer = 0;
    index_led = 0;
    led_state = 0;
    
    updateClockBuffer();
    
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

void updateClockBuffer(void)
{
    led_buffer[0] = hour / 10;
    led_buffer[1] = hour % 10;
    led_buffer[2] = minute / 10;
    led_buffer[3] = minute % 10;
}

void ex5_run(void)
{
    timer_counter++;
    led_timer++;
    
    if (timer_counter >= TIMER_250MS) {
        timer_counter = 0;
        
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
        update7SEG(index_led);
        

        if (index_led >= 2 && led_state) {
            HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
        } else {
            HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_SET);
        }
        
        index_led++;
        if (index_led >= MAX_LED) {
            index_led = 0;
        }
    }
    
    // LED đỏ: 0.5s tắt, 0.5s sáng ()
    if (led_timer >= 50) {
        led_timer = 0;
        led_state = !led_state;
        HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, led_state ? GPIO_PIN_RESET : GPIO_PIN_SET);
    }
}

void ex5_task(void)
{
    
}
