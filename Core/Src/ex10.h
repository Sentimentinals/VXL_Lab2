#ifndef __EX10_H__
#define __EX10_H__

#include "main.h"
#include "ex9.h"  // Inherit from ex9 (LED matrix + clock + display logic)

#define TIMER_ANIMATION (8 * TIMER_MATRIX)  // Shift after one full 8-column scan

// Animation variables
extern int animation_counter;
extern int animation_flag;

// Ex10 specific functions
void ex10_init(void);              // Initialize animation + inherit ex9
void ex10_run(void);               // Timer callback (inherit ex9 + animation timer)
void ex10_task(void);              // Main task (inherit ex9 + animation logic)

#endif /* __EX10_H__ */
