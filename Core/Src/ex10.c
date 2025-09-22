#include "ex10.h"

int animation_counter = 0;
int animation_flag = 0;

// Initialize exercise 10: inherit from ex9 + setup animation
void ex10_init(void)
{
    // Call ex9_init() to inherit all ex9 setup (LED matrix + clock + display)
    ex9_init();
}

// Timer interrupt callback: inherit ex9 timers + add animation timer
void ex10_run(void)
{
    ex9_run();
    
    animation_counter++;
    if (animation_counter >= TIMER_ANIMATION) {
        animation_counter = 0;
        animation_flag = 1;
    }
}

// Task function: inherit ex9 logic + add shift-right animation via column offset
void ex10_task(void)
{
    // Inherit ex9 logic (LED matrix + clock + display)
    ex9_task();
    
    if (animation_flag) {
        animation_flag = 0;
        
        // Move horizontally to the right by increasing column offset (wrap 0..7)
        extern int matrix_column_offset; // from ex9.c
        matrix_column_offset = (matrix_column_offset + 1) & 0x07;
    }
}
