#ifndef __EX9_H__
#define __EX9_H__

#include "main.h"
#include "ex8.h"  // Inherit from ex8 (complete clock + display logic)

#define TIMER_MATRIX 50  // 50ms per column for Proteus 8.17 compatibility (400ms total)

// LED Matrix variables
extern const int MAX_LED_MATRIX;
extern int index_led_matrix;
extern uint8_t matrix_buffer[8];

// LED Matrix function
void updateLEDMatrix(int index);

// Ex9 specific functions
void ex9_init(void);              // Initialize matrix and inherit ex7 setup
void ex9_run(void);               // Timer callback (matrix + inherit ex7 timers)
void ex9_task(void);              // Main task (matrix display + inherit ex7 logic)

#endif /* __EX9_H__ */
