#ifndef SHT3_H
#define SHT3_H

#include "main.h"

//SHT30设备地址
#define SHT30_ADDRESS (0x44 << 1)

//读取温湿度
HAL_StatusTypeDef SHT3X_Read(float *temp, float *humi);

//显示温湿度
void SHT3X_Display(void);

#endif