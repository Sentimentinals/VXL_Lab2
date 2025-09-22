#include "ex9.h"
// LED Matrix variables
const int MAX_LED_MATRIX = 8;
int index_led_matrix = 0;
uint8_t matrix_buffer[8] = {
    0x3C,  // 00111100
    0x66,  // 01100110
    0x66,  // 01100110
    0x7E,  // 01111110
    0x66,  // 01100110
    0x66,  // 01100110
    0x66,  // 01100110
    0x00   // 00000000
};
int matrix_column_offset = 0;  // 0..7

// LED Matrix display variables
static int matrix_timer_counter = 0;
static int matrix_timer_flag = 0;

// LED RED blinking variables
int led_red_timer_counter = 0;
int led_red_timer_flag = 0;

// Set software timer for LED RED blinking
void setLedRedTimer(int duration)
{
    led_red_timer_counter = duration / 10; // 10ms timer cycle
    led_red_timer_flag = 0;
}

// Update LED Matrix display based on index
void updateLEDMatrix(int index)
{
    // Turn off all columns first (set ENM inputs LOW to make ULN outputs HIGH-Z)
    HAL_GPIO_WritePin(GPIOA, ENM0_Pin | ENM1_Pin | ENM2_Pin | ENM3_Pin | 
                             ENM4_Pin | ENM5_Pin | ENM6_Pin | ENM7_Pin, GPIO_PIN_SET);
    
    // Scanned logical column with offset (wrap 0..7)
    int logical_col = (index + matrix_column_offset) & 0x07;

    // Set row data based on matrix_buffer[logical_col]
    uint8_t row_data = matrix_buffer[logical_col];
    
    // Active low rows: 0 = ON, 1 = OFF
    HAL_GPIO_WritePin(GPIOB, ROW0_Pin, (row_data & 0x01) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW1_Pin, (row_data & 0x02) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW2_Pin, (row_data & 0x04) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW3_Pin, (row_data & 0x08) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW4_Pin, (row_data & 0x10) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW5_Pin, (row_data & 0x20) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW6_Pin, (row_data & 0x40) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW7_Pin, (row_data & 0x80) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    
    // Enable physical column for current index (active low with PNP/ULN)
    switch(index) {
        case 0: HAL_GPIO_WritePin(GPIOA, ENM0_Pin, GPIO_PIN_RESET); break;
        case 1: HAL_GPIO_WritePin(GPIOA, ENM1_Pin, GPIO_PIN_RESET); break;
        case 2: HAL_GPIO_WritePin(GPIOA, ENM2_Pin, GPIO_PIN_RESET); break;
        case 3: HAL_GPIO_WritePin(GPIOA, ENM3_Pin, GPIO_PIN_RESET); break;
        case 4: HAL_GPIO_WritePin(GPIOA, ENM4_Pin, GPIO_PIN_RESET); break;
        case 5: HAL_GPIO_WritePin(GPIOA, ENM5_Pin, GPIO_PIN_RESET); break;
        case 6: HAL_GPIO_WritePin(GPIOA, ENM6_Pin, GPIO_PIN_RESET); break;
        case 7: HAL_GPIO_WritePin(GPIOA, ENM7_Pin, GPIO_PIN_RESET); break;
        default: break;
    }
}

// Initialize exercise 9: inherit from ex8 + setup LED matrix
void ex9_init(void)
{
    // Initialize matrix variables
    matrix_timer_counter = 0;
    index_led_matrix = 0;
    matrix_column_offset = 0;
    
    // Initialize LED matrix GPIO pins
    HAL_GPIO_WritePin(GPIOA, ENM0_Pin | ENM1_Pin | ENM2_Pin | ENM3_Pin | 
                             ENM4_Pin | ENM5_Pin | ENM6_Pin | ENM7_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, ROW0_Pin | ROW1_Pin | ROW2_Pin | ROW3_Pin |
                             ROW4_Pin | ROW5_Pin | ROW6_Pin | ROW7_Pin, GPIO_PIN_SET);
    
    // Initialize LED RED blinking timer
    setLedRedTimer(1000); // 1 second blinking
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET); // LED RED OFF initially
    
    // Call ex8_init() to inherit all ex8 setup (complete clock + display logic)
    ex8_init();
}

// Timer interrupt callback: inherit ex8 timers + add matrix timer
void ex9_run(void)
{
    // Call ex8_run() to inherit all ex8 timer logic (software timers only)
    ex8_run();
    
    // Add matrix display timer
    matrix_timer_counter++;
    if (matrix_timer_counter >= TIMER_MATRIX) {
        matrix_timer_counter = 0;
        matrix_timer_flag = 1;
    }

    // LED RED blinking timer
    if (led_red_timer_counter > 0) {
        led_red_timer_counter--;
        if (led_red_timer_counter == 0) {
            led_red_timer_flag = 1;
        }
    }
}

// Task function: inherit ex8 logic + add LED matrix display
void ex9_task(void)
{
    ex8_task();

    // Handle LED matrix display (multiplexed)
    if (matrix_timer_flag) {
        matrix_timer_flag = 0;
        
        updateLEDMatrix(index_led_matrix);
        
        index_led_matrix++;
        if (index_led_matrix >= MAX_LED_MATRIX) {
            index_led_matrix = 0;
        }
    }

    // Handle LED RED blinking (1s ON/OFF)
    if (led_red_timer_flag) {
        led_red_timer_flag = 0;
        HAL_GPIO_TogglePin(GPIOA, LED_RED_Pin);
        setLedRedTimer(1000); // Reset timer for next 1s
    }
}
