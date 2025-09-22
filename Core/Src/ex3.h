#ifndef __EX3_H__
#define __EX3_H__

#include "main.h"
#include "ex1.h"

#define TIMER_500MS 50

// Shared variables
extern const int MAX_LED;
extern int index_led;
extern int led_buffer[4];

void update7SEG(int index);
void ex3_init(void);
void ex3_run(void);
void ex3_task(void);

#endif /* __EX3_H__ */
