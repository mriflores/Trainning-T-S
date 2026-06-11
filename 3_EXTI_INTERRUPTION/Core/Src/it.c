
#include "main.h"
#include "stm32f4xx_it.h"

void SysTick_Handler(void)
{

  HAL_IncTick();

}


void EXTI15_10_IRQHandler(void)
{
  HAL_GPIO_EXTI_IRQHandler(B1_Pin); 
}