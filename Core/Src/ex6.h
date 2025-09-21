#ifndef __EX6_H__
#define __EX6_H__

#include "main.h"

// Software timer variables
extern int timer0_counter;
extern int timer0_flag;
extern int TIMER_CYCLE;

// Software timer functions
void ex6_init(void);
void setTimer0(int duration);
void timer_run(void);
void ex6_task(void);

#endif /* __EX6_H__ */
