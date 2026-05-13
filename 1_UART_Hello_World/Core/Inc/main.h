#ifndef  MAIN_H_
#define  MAIN_H_

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <string.h>


void SystemClockConfig(void); 
void UART2_Init(void);       
void Error_Handler(void); 




#endif