#include "ex9.h"
// LED Matrix variables
const int MAX_LED_MATRIX = 8;
int index_led_matrix = 0;
uint8_t matrix_buffer[8] = {
    0b00111100,  // 00111100
    0b01100110,  // 01100110
    0b01100110,  // 01100110
    0b01111110,  // 01111110
    0b01100110,  // 01100110
    0b01100110,  // 01100110
    0b01100110,  // 01100110
    0b00000000   // 00000000
};

// LED Matrix display variables
static int matrix_timer_counter = 0;
static int matrix_timer_flag = 0;

// LED RED blinking inherited from ex8.c (no duplicate timers)

// Update LED Matrix display - show full character A
void updateLEDMatrix(int index)
{
    HAL_GPIO_WritePin(GPIOA, ENM0_Pin | ENM1_Pin | ENM2_Pin | ENM3_Pin | 
                             ENM4_Pin | ENM5_Pin | ENM6_Pin | ENM7_Pin, GPIO_PIN_SET);
    
    HAL_GPIO_WritePin(GPIOB, ROW0_Pin | ROW1_Pin | ROW2_Pin | ROW3_Pin |
                             ROW4_Pin | ROW5_Pin | ROW6_Pin | ROW7_Pin, GPIO_PIN_SET);
    
    uint8_t col_data = matrix_buffer[index];
    
    // BƯỚC 4: Set rows dựa trên dữ liệu column (0 = ON, 1 = OFF)
    HAL_GPIO_WritePin(GPIOB, ROW0_Pin, (col_data & 0b10000000) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW1_Pin, (col_data & 0b01000000) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW2_Pin, (col_data & 0b00100000) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW3_Pin, (col_data & 0b00010000) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW4_Pin, (col_data & 0b00001000) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW5_Pin, (col_data & 0b00000100) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW6_Pin, (col_data & 0b00000010) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW7_Pin, (col_data & 0b00000001) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    
    // BƯỚC 5: Bật column hiện tại (chỉ 1 column tại 1 thời điểm)
    switch(index) {
        case 0: HAL_GPIO_WritePin(GPIOA, ENM0_Pin, GPIO_PIN_RESET); break;
        case 1: HAL_GPIO_WritePin(GPIOA, ENM1_Pin, GPIO_PIN_RESET); break;
        case 2: HAL_GPIO_WritePin(GPIOA, ENM2_Pin, GPIO_PIN_RESET); break;
        case 3: HAL_GPIO_WritePin(GPIOA, ENM3_Pin, GPIO_PIN_RESET); break;
        case 4: HAL_GPIO_WritePin(GPIOA, ENM4_Pin, GPIO_PIN_RESET); break;
        case 5: HAL_GPIO_WritePin(GPIOA, ENM5_Pin, GPIO_PIN_RESET); break;
        case 6: HAL_GPIO_WritePin(GPIOA, ENM6_Pin, GPIO_PIN_RESET); break;
        case 7: HAL_GPIO_WritePin(GPIOA, ENM7_Pin, GPIO_PIN_RESET); break;
    }
}

void ex9_init(void)
{
    // Initialize matrix variables
    matrix_timer_counter = 0;
    index_led_matrix = 0;
    
    // Initialize LED matrix GPIO pins
    HAL_GPIO_WritePin(GPIOA, ENM0_Pin | ENM1_Pin | ENM2_Pin | ENM3_Pin | 
                             ENM4_Pin | ENM5_Pin | ENM6_Pin | ENM7_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW0_Pin | ROW1_Pin | ROW2_Pin | ROW3_Pin |
                             ROW4_Pin | ROW5_Pin | ROW6_Pin | ROW7_Pin, GPIO_PIN_SET);
    
    // LED RED blinking inherited from ex8.c
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET); // LED RED OFF initially
    
    // Call ex8_init() to inherit all ex8 setup (complete clock + display logic)
    ex8_init();
}

// Timer interrupt callback: inherit ex8 timers + add matrix timer
void ex9_run(void)
{
    // Call ex8_run() to inherit all ex8 timer logic (software timers only)
    ex8_run();
    
    // Add matrix display timer (multiplexing only)
    matrix_timer_counter++;
    if (matrix_timer_counter >= TIMER_MATRIX) {
        matrix_timer_counter = 0;
        matrix_timer_flag = 1;
    }

    // LED RED blinking inherited from ex8.c
}

// Task function: inherit ex8 logic + add LED matrix display
void ex9_task(void)
{
    ex8_task();

    // Handle LED matrix display (multiplexed by row)
    if (matrix_timer_flag) {
        matrix_timer_flag = 0;
        
        updateLEDMatrix(index_led_matrix);
        
        index_led_matrix++;
        if (index_led_matrix >= MAX_LED_MATRIX) {
            index_led_matrix = 0;
        }
    }

    // LED RED blinking inherited from ex8.c
}
