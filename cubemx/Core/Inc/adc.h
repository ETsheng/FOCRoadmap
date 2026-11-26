/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    adc.h
  * @brief   This file contains all the function prototypes for
  *          the adc.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
typedef struct
{    
    u8      F_ADCReady;
    u16     u16_VBusAD;
	
	u16		u16_ADOffset_U;
	u16		u16_ADOffset_V;
	u16		u16_ADOffset_W;
    u16     u16_OffsetCnt;
    u32     u32_SumADOffset_U;
    u32     u32_SumADOffset_V;
    u32     u32_SumADOffset_W;
	
    u16     u16_AD_CurrentU;
    u16     u16_AD_CurrentV;
    u16     u16_AD_CurrentW;
	
	q_t		Q_CurrentU;
	q_t		Q_CurrentV;
	q_t		Q_CurrentW;
	
	u16		u16OldCurrentCnt;
}ADCData;
/* USER CODE END Includes */

extern ADC_HandleTypeDef hadc1;

/* USER CODE BEGIN Private defines */
extern ADCData unADC;
/* USER CODE END Private defines */

void MX_ADC1_Init(void);

/* USER CODE BEGIN Prototypes */
extern void ADC_VBUS_Start(void);
extern u8 ADC_OffsetSub(void);
extern void ADC_OffsetReset(void);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */

