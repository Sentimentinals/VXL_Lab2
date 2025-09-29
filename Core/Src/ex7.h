#ifndef __EX7_H__
#define __EX7_H__

#include "main.h"
#include "ex5.h"  // Inherit clock logic from ex5
#include "ex6.h"  // Inherit software timer functions from ex6

// Timer definitions
#define TIMER_500MS 50   // 500ms for display switching (50 * 10ms)  
#define TIMER_1S 100     // 1s for clock update (100 * 10ms)

// Clock variables (inherited from ex5)
extern int hour, minute, second;
extern int led_buffer[4];  // From ex3 (via ex5)

// Ex7 functions
void ex7_init(void);           // Initialize GPIO and variables
void updateClockBuffer(void);  // Update clock display buffer (from ex5)
void ex7_updateClock(void);    // Update hour/minute/second values (ex7 version)
void ex7_run(void);            // Timer callback logic  
void ex7_task(void);           // Task logic (display + clock update)

// Software timer functions (inherited from ex6)
void setTimer0(int duration);  // From ex6
extern int timer0_counter, timer0_flag;  // From ex6

#endif /* __EX7_H__ */