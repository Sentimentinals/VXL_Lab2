#include "ex1.h"
#include "main.h"

static int timer_counter = 0;
static int current_display = 0;
static int led_red_state = 0;

// Initialize exercise 1: setup GPIO pins and variables
void ex1_init(void)
{
    timer_counter = 0;
    current_display = 0;
    led_red_state = 0;
    
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

// Display number on 7-segment LED
void display7SEG(int num)
{
    switch(num) {
        case 0:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_SET);
            break;
            
        case 1:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_SET);
            break;
            
        case 2:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_RESET);
            break;
            
        case 3:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_RESET);  // a on
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_RESET);  // b on
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);  // c on
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_RESET);  // d on
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_SET);    // e off
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_SET);    // f off
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_RESET);  // g on
            break;
            
        case 4:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_SET);    // a off
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_RESET);  // b on
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);  // c on
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_SET);    // d off
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_SET);    // e off
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_RESET);  // f on
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_RESET);  // g on
            break;
            
        case 5:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_RESET);  // a on
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_SET);    // b off
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);  // c on
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_RESET);  // d on
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_SET);    // e off
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_RESET);  // f on
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_RESET);  // g on
            break;
            
        case 6:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_RESET);  // a on
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_SET);    // b off
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);  // c on
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_RESET);  // d on
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_RESET);  // e on
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_RESET);  // f on
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_RESET);  // g on
            break;
            
        case 7:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_RESET);  // a on
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_RESET);  // b on
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);  // c on
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_SET);    // d off
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_SET);    // e off
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_SET);    // f off
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_SET);    // g off
            break;
            
        case 8:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_RESET);  // a on
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_RESET);  // b on
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);  // c on
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_RESET);  // d on
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_RESET);  // e on
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_RESET);  // f on
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_RESET);  // g on
            break;
            
        case 9:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin, GPIO_PIN_RESET);  // a on
            HAL_GPIO_WritePin(GPIOB, SEG1_Pin, GPIO_PIN_RESET);  // b on
            HAL_GPIO_WritePin(GPIOB, SEG2_Pin, GPIO_PIN_RESET);  // c on
            HAL_GPIO_WritePin(GPIOB, SEG3_Pin, GPIO_PIN_RESET);  // d on
            HAL_GPIO_WritePin(GPIOB, SEG4_Pin, GPIO_PIN_SET);    // e off
            HAL_GPIO_WritePin(GPIOB, SEG5_Pin, GPIO_PIN_RESET);  // f on
            HAL_GPIO_WritePin(GPIOB, SEG6_Pin, GPIO_PIN_RESET);  // g on
            break;
            
        default:
            HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
            break;
    }
}

// Timer interrupt callback: execute task directly in interrupt
void ex1_run(void)
{
    timer_counter++;
    
    if (timer_counter >= TIMER_500MS) {
        timer_counter = 0;
        
        // Turn off all segments first
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin, GPIO_PIN_SET);
        
        if (current_display == 0) {
            // Display number "1" on first seven segment
            display7SEG(1);
            HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_RESET);
            current_display = 1;
        } else {
            // Display number "2" on second seven segment
            display7SEG(2);
            HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_RESET);
            current_display = 0;
        }
    }
    
    // LED red blinking every second (100 * 10ms = 1000ms)
    if (timer_counter % 100 == 0) {
        led_red_state = !led_red_state;
        HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, led_red_state ? GPIO_PIN_RESET : GPIO_PIN_SET);
    }
}


void ex1_task(void)
{

}
