#include "ex10.h"

int animation_counter = 0;
int animation_flag = 0;
int shift_offset = 0; // Current shift position (0-7)


void ex10_init(void)
{
    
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

void ex10_task(void)
{
    
    ex9_task();
    
    if (animation_flag) {
        animation_flag = 0;
        
        extern uint8_t matrix_buffer[8]; // from ex9.c
        
        // For each row, shift bits to the left (rotate left)
        for (int row = 0; row < 8; row++) {
            uint8_t msb = matrix_buffer[row] & 0b10000000;
            
            matrix_buffer[row] = matrix_buffer[row] << 1;
            
            matrix_buffer[row] |= (msb >> 7);
        }
        
        shift_offset = (shift_offset + 1) & 0x07;
    }
}
