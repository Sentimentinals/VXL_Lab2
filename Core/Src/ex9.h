#ifndef __EX9_H__
#define __EX9_H__

#include "main.h"
#include "ex8.h"  // Inherit from ex8 (complete clock + display logic)

#define TIMER_MATRIX 30  // 30ms per column for smooth display (300ms total)
#define TIMER_LED_RED 100 // 100ms for LED RED blinking (1s ON/OFF)

// LED Matrix variables
extern const int MAX_LED_MATRIX;
extern int index_led_matrix;
extern uint8_t matrix_buffer[8];
extern int matrix_column_offset;  // Column offset for horizontal animation

// LED Matrix function
void updateLEDMatrix(int index);

// LED RED blinking variables
extern int led_red_timer_counter;
extern int led_red_timer_flag;
void setLedRedTimer(int duration);

// Ex9 specific functions
void ex9_init(void);              // Initialize matrix and inherit ex7 setup
void ex9_run(void);               // Timer callback (matrix + inherit ex7 timers)
void ex9_task(void);              // Main task (matrix display + inherit ex7 logic)

#endif /* __EX9_H__ */
