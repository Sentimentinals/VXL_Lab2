#include "ex7.h"

// Software timer variables
int timer0_counter = 0;
int timer0_flag = 0;
int TIMER_CYCLE = 10;

// Clock variables
int hour = 15, minute = 8, second = 50;
int led_buffer[4] = {0, 0, 0, 0};

// Display variables
static int timer_counter = 0;
static int index_led = 0;
static int timer_flag = 0;

// DOT blinking variables
static int dot_counter = 0;
static int dot_flag = 0;
static int dot_state = 0;

// Initialize exercise 7: setup GPIO pins and variables
void ex7_init(void)
{
    timer_counter = 0;
    index_led = 0;
    dot_counter = 0;
    dot_state = 0;
    
    // Initialize software timer
    timer0_counter = 0;
    timer0_flag = 0;
    
    // Initialize clock buffer
    updateClockBuffer();
    
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

// Set software timer duration
void setTimer0(int duration)
{
    timer0_counter = duration / TIMER_CYCLE;
    timer0_flag = 0;
}

// Run software timer (called in timer interrupt)
void timer_run(void)
{
    if (timer0_counter > 0) {
        timer0_counter--;
        if (timer0_counter == 0) {
            timer0_flag = 1;
        }
    }
}

// Update clock buffer with current time
void updateClockBuffer(void)
{
    led_buffer[0] = hour / 10;
    led_buffer[1] = hour % 10;
    led_buffer[2] = minute / 10;
    led_buffer[3] = minute % 10;
}

// Timer interrupt callback: count timer and set flag
void ex7_run(void)
{
    timer_counter++;
    
    if (timer_counter >= TIMER_250MS) {
        timer_counter = 0;
        timer_flag = 1;
    }
    
    // DOT blinking every 500ms (50 * 10ms)
    dot_counter++;
    if (dot_counter >= 50) {
        dot_counter = 0;
        dot_flag = 1;
    }
}

// Task function: handle clock display switching
void ex7_task(void)
{
    if (timer_flag) {
        timer_flag = 0;
        
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
        update7SEG(index_led);
        
        index_led++;
        if (index_led >= MAX_LED) {
            index_led = 0;
        }
    }
    
    // DOT blinking in main function
    if (dot_flag) {
        dot_flag = 0;
        
        dot_state = !dot_state;
        if (dot_state) {
            HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
        }
    }
}

// Update clock every second using software timer
void ex7_update_clock(void)
{
    if (timer0_flag == 1) {
        timer0_flag = 0;
        
        second++;
        if (second >= 60) {
            second = 0;
            minute++;
            if (minute >= 60) {
                minute = 0;
                hour++;
                if (hour >= 24) {
                    hour = 0;
                }
            }
        }
        
        updateClockBuffer();
        setTimer0(1000); // Reset timer for 1 second
    }
}
