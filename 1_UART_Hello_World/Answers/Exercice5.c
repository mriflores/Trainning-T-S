#include "../Core/Inc/main.h"

void SysTick_Handler(){
    HAL_IncTick();
    HAL_SYSTICK_IRQHandler();
}
