#ifndef __EX9_H__
#define __EX9_H__

#include "main.h"

#define TIMER_MATRIX 2  // 2ms per column for smooth display (125Hz refresh rate)

// LED Matrix variables
extern const int MAX_LED_MATRIX;
extern int index_led_matrix;
extern uint8_t matrix_buffer[8];

// LED Matrix functions
void ex9_init(void);
void updateLEDMatrix(int index);
void ex9_run(void);
void ex9_task(void);

#endif /* __EX9_H__ */
