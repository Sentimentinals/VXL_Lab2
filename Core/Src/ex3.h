#ifndef __EX3_H__
#define __EX3_H__

#include "main.h"

// 7-segment display variables
extern const int MAX_LED;
extern int index_led;
extern int led_buffer[4];

// 7-segment display function
void update7SEG(int index);

// Ex3 specific functions
void ex3_init(void);              // Initialize GPIO and variables
void ex3_run(void);               // Timer callback (multiplexing in interrupt)
void ex3_task(void);              // Main task (empty for Ex1-5 approach)

#endif /* __EX3_H__ */