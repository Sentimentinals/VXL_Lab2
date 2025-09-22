#include "ex1.h"
#include "main.h"

static int timer_counter = 0;
static int current_display = 0;

// Initialize exercise 1: setup GPIO pins and variables
void ex1_init(void)
{
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin, GPIO_PIN_SET);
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
        
        // Execute task directly in interrupt
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin, GPIO_PIN_SET);
        
        if (current_display == 0) {
            display7SEG(1);
            HAL_GPIO_WritePin(GPIOA, EN0_Pin, GPIO_PIN_RESET);
            current_display = 1;
        } else {
            display7SEG(2);
            HAL_GPIO_WritePin(GPIOA, EN1_Pin, GPIO_PIN_RESET);
            current_display = 0;
        }
    }
}

// Task function: empty (all processing in interrupt)
void ex1_task(void)
{
    // Empty - all processing moved to ex1_run() for interrupt execution
}