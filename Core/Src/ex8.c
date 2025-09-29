#include "ex8.h"
#include "ex5.h"  // For hour, minute, second, updateClockBuffer
#include "ex3.h"  // For update7SEG, index_led, MAX_LED

// Clock variables (inherited from ex5 - use extern)
// hour, minute, second are defined in ex5.c

int display_timer_counter = 0;
int display_timer_flag = 0;
int led_timer_counter = 0;        // Gộp dot và LED red chung
int led_timer_flag = 0;           // Gộp dot và LED red chung
int clock_timer_counter = 0;
int clock_timer_flag = 0;


// Set display switching timer (500ms)
void setDisplayTimer(int duration)
{
    display_timer_counter = duration / 10;  // 10ms timer cycle
    display_timer_flag = 0;
}

// Set LED blinking timer (1s) - gộp dot và LED red
void setLedTimer(int duration)
{
    led_timer_counter = duration / 10;  // 10ms timer cycle
    led_timer_flag = 0;
}

// Set clock update timer (1s)
void setClockTimer(int duration)
{
    clock_timer_counter = duration / 10;  // 10ms timer cycle
    clock_timer_flag = 0;
}

// Initialize exercise 8: setup GPIO pins and variables
void ex8_init(void)
{
    extern int index_led;  // From ex3.c
    index_led = 0;
    
    // Initialize all software timers
    setDisplayTimer(500);  
    setLedTimer(1000);     
    setClockTimer(1000);
    
    updateClockBuffer();  // From ex5.c
    
    // Simple GPIO initialization
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, LED_RED_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOA, dot_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, SEG0_Pin|SEG1_Pin|SEG2_Pin|SEG3_Pin|SEG4_Pin|SEG5_Pin|SEG6_Pin, GPIO_PIN_SET);
}

// Update clock values (hour, minute, second)
void updateClock(void)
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


void ex8_run(void)
{
    // Display switching software timer - NO GPIO processing in interrupt!
    if (display_timer_counter > 0) {
        display_timer_counter--;
        if (display_timer_counter == 0) {
            display_timer_flag = 1;
        }
    }
    
    if (led_timer_counter > 0) {
        led_timer_counter--;
        if (led_timer_counter == 0) {
            led_timer_flag = 1;
        }
    }
    
    // Clock update software timer - NO complex logic in interrupt!
    if (clock_timer_counter > 0) {
        clock_timer_counter--;
        if (clock_timer_counter == 0) {
            clock_timer_flag = 1;
        }
    }
}

// Task function: ALL processing moved to main (including update7SEG)
void ex8_task(void)
{
    extern int index_led;     
    extern const int MAX_LED; 
    
    if (display_timer_flag) {
        display_timer_flag = 0;
        
        // ALL display processing moved to main (Ex8 requirement - opposite of Ex1-5)
        HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);
        update7SEG(index_led);  
        
        index_led++;
        if (index_led >= MAX_LED) {
            index_led = 0;
        }
        
        setDisplayTimer(500);
    }
    
    if (led_timer_flag) {
        led_timer_flag = 0;
        
        HAL_GPIO_TogglePin(GPIOA, dot_Pin);
        HAL_GPIO_TogglePin(GPIOA, LED_RED_Pin);
        
        setLedTimer(1000);
    }
    
    if (clock_timer_flag) {
        clock_timer_flag = 0;
        
        updateClock();
        
        setClockTimer(1000);
    }
}
