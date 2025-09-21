#include "ex10.h"

// LED Matrix variables
const int MAX_LED_MATRIX = 8;
int index_led_matrix = 0;

// Original character "A" pattern
const uint8_t char_A_pattern[8] = {
    0x1C,  // 00011100 -   XXX     
    0x22,  // 00100010 -  X   X    
    0x41,  // 01000001 - X     X   
    0x41,  // 01000001 - X     X   
    0x7F,  // 01111111 - XXXXXXX   
    0x41,  // 01000001 - X     X   
    0x41,  // 01000001 - X     X   
    0x00   // 00000000 -           
};

// Dynamic matrix buffer for animation
uint8_t matrix_buffer[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

// Animation variables
static int timer_counter = 0;
static int timer_flag = 0;
static int animation_counter = 0;
static int animation_flag = 0;
static int shift_position = 0;

// Initialize exercise 10: setup GPIO pins and variables
void ex10_init(void)
{
    timer_counter = 0;
    animation_counter = 0;
    index_led_matrix = 0;
    shift_position = 0;
    
    // Initialize matrix buffer with character A
    for(int i = 0; i < 8; i++) {
        matrix_buffer[i] = char_A_pattern[i];
    }
    
    // Turn off all columns initially (HIGH = OFF for PNP via ULN2803)
    HAL_GPIO_WritePin(GPIOA, ENM0_Pin | ENM1_Pin | ENM2_Pin | ENM3_Pin | 
                             ENM4_Pin | ENM5_Pin | ENM6_Pin | ENM7_Pin, GPIO_PIN_SET);
    
    // Clear all rows initially (LOW = OFF)
    HAL_GPIO_WritePin(GPIOB, ROW0_Pin | ROW1_Pin | ROW2_Pin | ROW3_Pin |
                             ROW4_Pin | ROW5_Pin | ROW6_Pin | ROW7_Pin, GPIO_PIN_RESET);
}

// Update LED Matrix display based on index
void updateLEDMatrix(int index)
{
    // Turn off all columns first
    HAL_GPIO_WritePin(GPIOA, ENM0_Pin | ENM1_Pin | ENM2_Pin | ENM3_Pin | 
                             ENM4_Pin | ENM5_Pin | ENM6_Pin | ENM7_Pin, GPIO_PIN_SET);
    
    // Set row data based on matrix_buffer[index]
    uint8_t row_data = matrix_buffer[index];
    
    HAL_GPIO_WritePin(GPIOB, ROW0_Pin, (row_data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, ROW1_Pin, (row_data & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, ROW2_Pin, (row_data & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, ROW3_Pin, (row_data & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, ROW4_Pin, (row_data & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, ROW5_Pin, (row_data & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, ROW6_Pin, (row_data & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, ROW7_Pin, (row_data & 0x80) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    
    // Turn on corresponding column
    switch(index) {
        case 0:
            HAL_GPIO_WritePin(GPIOA, ENM0_Pin, GPIO_PIN_RESET);
            break;
        case 1:
            HAL_GPIO_WritePin(GPIOA, ENM1_Pin, GPIO_PIN_RESET);
            break;
        case 2:
            HAL_GPIO_WritePin(GPIOA, ENM2_Pin, GPIO_PIN_RESET);
            break;
        case 3:
            HAL_GPIO_WritePin(GPIOA, ENM3_Pin, GPIO_PIN_RESET);
            break;
        case 4:
            HAL_GPIO_WritePin(GPIOA, ENM4_Pin, GPIO_PIN_RESET);
            break;
        case 5:
            HAL_GPIO_WritePin(GPIOA, ENM5_Pin, GPIO_PIN_RESET);
            break;
        case 6:
            HAL_GPIO_WritePin(GPIOA, ENM6_Pin, GPIO_PIN_RESET);
            break;
        case 7:
            HAL_GPIO_WritePin(GPIOA, ENM7_Pin, GPIO_PIN_RESET);
            break;
        default:
            break;
    }
}

// Shift character to the left
void shiftLeft(void)
{
    for(int i = 0; i < 8; i++) {
        // Left shift each row, wrap around MSB to LSB
        uint8_t msb = (matrix_buffer[i] & 0x80) ? 0x01 : 0x00;  // Save MSB
        matrix_buffer[i] = (matrix_buffer[i] << 1) | msb;       // Shift left and add MSB to LSB
    }
}

// Reset animation to original position
void resetAnimation(void)
{
    for(int i = 0; i < 8; i++) {
        matrix_buffer[i] = char_A_pattern[i];
    }
    shift_position = 0;
}

// Timer interrupt callback: count timer and set flag
void ex10_run(void)
{
    // Display refresh timer
    timer_counter++;
    if (timer_counter >= TIMER_MATRIX) {
        timer_counter = 0;
        timer_flag = 1;
    }
    
    // Animation timer (slower for visible animation)
    animation_counter++;
    if (animation_counter >= TIMER_ANIMATION) {
        animation_counter = 0;
        animation_flag = 1;
    }
}

// Task function: handle LED matrix display and animation
void ex10_task(void)
{
    // Handle display refresh
    if (timer_flag) {
        timer_flag = 0;
        
        updateLEDMatrix(index_led_matrix);
        
        index_led_matrix++;
        if (index_led_matrix >= MAX_LED_MATRIX) {
            index_led_matrix = 0;
        }
    }
    
    // Handle animation
    if (animation_flag) {
        animation_flag = 0;
        
        shiftLeft();
        shift_position++;
        
        // Reset animation after 8 shifts (complete rotation)
        if (shift_position >= 8) {
            resetAnimation();
        }
    }
}
