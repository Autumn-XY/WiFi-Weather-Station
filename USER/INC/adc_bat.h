#ifndef _ADC_BAT_H
#define _ADC_BAT_H

#include "stm32f10x.h"
#include "stdio.h"

#define FILTERARR_MAXNUM    11      // 滤波数组长度（奇数）
#define BAT_FULL_VAL        4095    // 满电ADC值（需硬件校准）
#define BAT_EMPTY_VAL       2048    // 没电ADC值（需硬件校准）

void adc_bat_Init(void);
u16 Get_BatVal(void);
void BatVal_Sort(u16 *arr,u8 num);
u16 FilterBatVal(void);
u8 GetBatPerVal(u16 bat_adc_val);

#endif
