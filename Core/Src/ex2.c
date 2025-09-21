#include "ex2.h"

static int timer_counter = 0;
static int current_display = 0;
static int display_state = 0;
static int timer_flag = 0;

static const int time_digits[4] = {1, 2, 3, 0};

void ex2_init(void)
{
    timer_counter = 0;
    current_display = 3;  // Bắt đầu từ 3, sau khi +1 sẽ thành 0 (số 1)
    display_state = 0;    // Bắt đầu với state OFF
    timer_flag = 0;       // Không set flag, để timer tự nhiên trigger
    
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

// Timer interrupt callback: count timer and set flag (optimized)
void ex2_run(void)
{
    if (++timer_counter >= TIMER_500MS) {
        timer_counter = 0;
        timer_flag = 1;
    }
}

void ex2_task(void)
{
    if (!timer_flag) return;
    
    timer_flag = 0;
    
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
        HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_RESET);
    } else {
        HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    }
}
