#include "ex2.h"

static int timer_counter = 0;
static int current_display = 0;
static int display_state = 0;
static int timer_flag = 0;
static int led_red_state = 0;

static const int time_digits[4] = {1, 2, 3, 0};

void ex2_init(void)
{
    timer_counter = 0;
    current_display = 3;  // Pre-load to 3, so (3+1)&0x03 = 0 for the first display
    display_state = 0;    // Start with state OFF
    timer_flag = 0;       // Let timer naturally trigger
    led_red_state = 0;
    
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

// Timer interrupt callback AND task execution (Ex1-5 approach: all in interrupt)
void ex2_run(void)
{
    timer_counter++;
    
    if (timer_counter >= TIMER_500MS) {
        timer_counter = 0;
        
        // Execute task directly in interrupt (Ex1-5 optimization)
        display_state = !display_state;
        if (display_state) {
            current_display = (current_display + 1)%4;
        }
        
        // Turn off all displays first
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
        
        if (display_state) {
            display7SEG(time_digits[current_display]);
            
            switch(current_display) {
                case 0: HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_RESET); break;
                case 1: HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_RESET); break;
                case 2: HAL_GPIO_WritePin(GPIOA, EN2_Pin, GPIO_PIN_RESET); break;
                case 3: HAL_GPIO_WritePin(GPIOA, EN3_Pin, GPIO_PIN_RESET); break;
            }
            
            HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
        }
    }
    
    // LED red blinking every second (100 * 10ms = 1000ms)
    if (timer_counter % 100 == 0) {
        led_red_state = !led_red_state;
        HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, led_red_state ? GPIO_PIN_RESET : GPIO_PIN_SET);
    }
}
void ex2_task(void)
{
    
}