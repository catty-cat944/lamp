#ifndef CHANGE_H
#define CHANGE_H

#include "main.h"

#define MODE_NORMAL    0U   //正常模式
#define MODE_HOUR      1U   //调整小时
#define MODE_MINUTE    2U   //调整分钟

uint16_t ADC_Read(void);
void Time_set(void);

#endif

