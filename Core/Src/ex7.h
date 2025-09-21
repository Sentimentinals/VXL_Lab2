#ifndef __EX7_H__
#define __EX7_H__

#include "main.h"
#include "ex3.h"

#define TIMER_250MS 25

// Software timer variables
extern int timer0_counter;
extern int timer0_flag;
extern int TIMER_CYCLE;

// Clock variables
extern int hour, minute, second;
extern int led_buffer[4];

// Software timer functions
void ex7_init(void);
void setTimer0(int duration);
void timer_run(void);
void updateClockBuffer(void);
void ex7_run(void);
void ex7_task(void);
void ex7_update_clock(void);

#endif /* __EX7_H__ */
