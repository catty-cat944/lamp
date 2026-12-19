# ifndef _TIME_H
# define _TIME_H

# include "stm32f1xx_hal.h"

void Time_Init(uint8_t hour,uint8_t minute ,uint8_t second);
void Time_Display(void );

# endif 
