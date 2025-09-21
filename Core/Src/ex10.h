#ifndef __EX10_H__
#define __EX10_H__

#include "main.h"

#define TIMER_MATRIX 2      // 2ms per column for smooth display
#define TIMER_ANIMATION 300 // 300ms per animation step (adjust for speed)

// LED Matrix variables
extern const int MAX_LED_MATRIX;
extern int index_led_matrix;
extern const uint8_t char_A_pattern[8];
extern uint8_t matrix_buffer[8];

// LED Matrix functions
void ex10_init(void);
void updateLEDMatrix(int index);
void shiftLeft(void);
void resetAnimation(void);
void ex10_run(void);
void ex10_task(void);

#endif /* __EX10_H__ */
