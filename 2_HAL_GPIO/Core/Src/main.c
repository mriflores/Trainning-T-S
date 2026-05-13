#include "main.h"

void GPIO_init(void);
void Error_Handler(void);

int main(void){ 
  HAL_Init();
  GPIO_init();


  
  while (1) {
    // 1. Write the function to set the pin HIGH (ON)

    HAL_Delay(500);

    // 2. Write the function to set the pin LOW (OFF)
    
    HAL_Delay(500);
  }
  
}


void GPIO_init(void)
{
// 1. Enable the GPIOA peripheral clock
GPIO_InitTypeDef blink;
// Modify the line below with the correct HAL constant
 blink.Pin = ;
 blink.Alternate = ;
 blink.Mode =;
 blink.Pull = ; 
 blink.Speed = ; 
 HAL_GPIO_Init(GPIOA, &blink);

}


void Error_Handler(void){
  while(1);
}