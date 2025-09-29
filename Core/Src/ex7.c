#include "ex7.h"

// Clock variables (inherited from ex5 - use extern)
extern int hour, minute, second;

static int display_counter = 0;
static int display_flag = 0;

static int led_counter = 0;        // Gộp dot và LED red chung
static int led_flag = 0;           // Gộp dot và LED red chung


void ex7_init(void)
{
    display_counter = 0;
    led_counter = 0;        // Gộp dot và LED red chung
    extern int index_led; 
    index_led = 0;
    
    setTimer0(1000);  // Start with 1 second
    
    updateClockBuffer();
    
    // Simple GPIO initialization
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);  // DOT controlled in ex7_task
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

// updateClockBuffer function inherited from ex5.c

// Update clock values (hour, minute, second) - ex7 version
void ex7_updateClock(void)
{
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
    updateClockBuffer();  // Update display buffer
}

// Timer interrupt callback: ONLY hardware timers (Ex7 requirement - opposite of Ex1-5)
void ex7_run(void)
{
    // Display switching timer (500ms) - sets flag only
    display_counter++;
    if (display_counter >= TIMER_500MS) {
        display_counter = 0;
        display_flag = 1;
    }
    
    // LED blinking timer (1s) - gộp dot và LED red - sets flag only
    led_counter++;
    if (led_counter >= TIMER_1S) {
        led_counter = 0;
        led_flag = 1;
    }
    
    // Clock update timer (1s using software timer from ex6)
    timer_run();  // From ex6.c - manages timer0_counter and timer0_flag
}
void ex7_task(void)
{
    extern int index_led;     // From ex3.h (via ex5.h)
    extern const int MAX_LED; // From ex3.h (via ex5.h)
    extern int timer0_flag;   // From ex6.h
    
    // Handle display switching (500ms cycle) 
    if (display_flag) {
        display_flag = 0;
        
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
        update7SEG(index_led);  // From ex3.c (via ex5.h)
        
        index_led++;
        if (index_led >= MAX_LED) {
            index_led = 0;
        }
    }
    
    // Handle LED blinking (1s ON/OFF) - gộp dot và LED red
    if (led_flag) {
        led_flag = 0;
        HAL_GPIO_TogglePin(GPIOA, dot_Pin);
        HAL_GPIO_TogglePin(GPIOA, LED_RED_Pin);
    }
    
    // Handle clock update (1s using software timer from ex6)
    if (timer0_flag == 1) {
        ex7_updateClock();
        setTimer0(1000);  // Reset timer for next 1s (from ex6)
    }
}