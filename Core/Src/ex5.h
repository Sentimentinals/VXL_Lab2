#ifndef __EX5_H__
#define __EX5_H__

#include "main.h"
#include "ex3.h"

// Clean timing - 1 second total display cycle (4 digits * 250ms = 1000ms)

// Clock variables
#define TIMER_250MS 25  // 250ms per digit for 1 second total cycle
extern int hour, minute, second;
extern int led_buffer[4];

// Functions (reusing update7SEG from ex3)
void ex5_init(void);           // Khởi tạo GPIO và biến
void updateClockBuffer(void);  // Core clock logic
void ex5_run(void);            // Timer callback logic (chỉ đếm counter và set flag)
void ex5_task(void);           // Task logic (điều khiển GPIO, gọi trong while loop main)

#endif /* __EX5_H__ */
