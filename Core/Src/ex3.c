#include "ex3.h"
#include "ex1.h"  // For display7SEG function

const int MAX_LED = 4;
int index_led = 0;
int led_buffer[4] = {1, 2, 3, 4};

static int timer_counter = 0;
static int led_red_state = 0;

// Initialize exercise 3: setup GPIO pins and variables
void ex3_init(void)
{
    timer_counter = 0;
    index_led = 0;
    led_red_state = 0;
    
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

// Update 7-segment display based on index
void update7SEG(int index)
{
    switch(index) {
        case 0:
            display7SEG(led_buffer[0]);
            HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN2_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN3_Pin, GPIO_PIN_SET);
            break;
            
        case 1:
            display7SEG(led_buffer[1]);
            HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, EN2_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN3_Pin, GPIO_PIN_SET);
            break;
            
        case 2:
            display7SEG(led_buffer[2]);
            HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN2_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, EN3_Pin, GPIO_PIN_SET);
            break;
            
        case 3:
            display7SEG(led_buffer[3]);
            HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN2_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, EN3_Pin, GPIO_PIN_RESET);
            break;
            
        default:
            HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
            break;
    }
}

// Timer interrupt callback AND task execution (Ex1-5 approach: all in interrupt)
void ex3_run(void)
{
    timer_counter++;
    
    if (timer_counter >= 100) {
        timer_counter = 0;
        
        update7SEG(index_led++);
        
        if (index_led >= MAX_LED) {
            index_led = 0;
        }
    }
    
    // LED red blinking every second (100 * 10ms = 1000ms)
    if (timer_counter % 100 == 0) {
        led_red_state = !led_red_state;
        HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, led_red_state ? GPIO_PIN_RESET : GPIO_PIN_SET);
    }
}

// Task function: empty for Ex1-5 (all processing in interrupt)
void ex3_task(void)
{
    // Empty - all processing moved to ex3_run() for Ex1-5 optimization
}
