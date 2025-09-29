#include "ex4.h"

static int led_switch_count = 0;
static int dot_state = 0;
static int led_switch_flag = 0;
static int dot_flag = 1;
static int led_red_state = 0;

// Initialize exercise 4: setup GPIO pins and variables
void ex4_init(void)
{
    led_switch_count = 0;
    index_led = 0; 
    dot_state = 0;
    led_red_state = 0;
    
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}


// Timer interrupt callback AND task execution (Ex1-5 approach: all in interrupt)
void ex4_run(void)
{
    led_switch_count++;
    if (led_switch_count >= 1) {
        led_switch_count = 0;
        
        // Execute LED switching task directly in interrupt
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
        update7SEG(index_led);
        
        index_led++;
        if (index_led >= MAX_LED) {
            index_led = 0;
        }
    }
    
    // Execute DOT blinking task directly in interrupt
    dot_state = !dot_state;
    if (dot_state) {
        HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_SET);
    } else {
        HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
    }
    
    // LED red blinking every second (100 * 10ms = 1000ms)
    if (led_switch_count % 100 == 0) {
        led_red_state = !led_red_state;
        HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, led_red_state ? GPIO_PIN_RESET : GPIO_PIN_SET);
    }
}

// Task function: empty for Ex1-5 (all processing in interrupt)
void ex4_task(void)
{
    // Empty - all processing moved to ex4_run() for Ex1-5 optimization
}
