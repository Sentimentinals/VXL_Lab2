#ifndef __EX8_H__
#define __EX8_H__

#include "main.h"
#include "ex5.h"  // Inherit clock logic from ex5
#include "ex6.h"  // Inherit software timer functions from ex6
#include "ex3.h"  // For update7SEG, index_led, MAX_LED

// Timer definitions for software timers only
#define TIMER_500MS_CYCLES 50   // 500ms = 50 * 10ms cycles for display switching
#define TIMER_1S_CYCLES 100     // 1s = 100 * 10ms cycles for DOT and clock

// Clock variables (inherited from ex5)
extern int hour, minute, second;
extern int led_buffer[4];  // From ex3 (via ex5)
extern int index_led;      // From ex3
extern const int MAX_LED;  // From ex3

// Ex8 functions
void ex8_init(void);           // Initialize GPIO and variables
void updateClockBuffer(void);  // Update clock display buffer (from ex5)
void updateClock(void);        // Update hour/minute/second values
void update7SEG(int index);    // Update 7-segment display (from ex3)
void ex8_run(void);            // Timer interrupt: ONLY software timers
void ex8_task(void);           // Main task: ALL processing moved here

// Software timer management (based on ex6)
void setDisplayTimer(int duration);
void setLedTimer(int duration);        // Gộp dot và LED red
void setClockTimer(int duration);

// Timer variables (exposed for main task)
extern int display_timer_counter, display_timer_flag;
extern int led_timer_counter, led_timer_flag;        // Gộp dot và LED red
extern int clock_timer_counter, clock_timer_flag;

#endif /* __EX8_H__ */