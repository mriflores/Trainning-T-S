
#include "main.h"
#include "stm32f4xx_hal_gpio.h"

UART_HandleTypeDef huart2;


void SystemClock_Config(void);
static void MX_GPIO_Init(void);


/* Question 4 */
void ___________________(uint16_t GPIO_Pin)
{
  if(GPIO_Pin == _________________________) {
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
    } else {
      __NOP();
  }
}

int main(void)
{

  HAL_Init();
  
  MX_GPIO_Init();
    
  /* Question 3 */
  while (1){

  }
}



static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*  Question 1  */
  /* Button Configuration */
  GPIO_InitStruct.Pin = ______________;
  GPIO_InitStruct.Mode = ______________;
  GPIO_InitStruct.Pull = _______________;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*LED  BLINK*/
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  

  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* Question 2 */
  /*Set Priority and Enable IRQ*/
  HAL_NVIC_;
  HAL_NVIC_;

}

void Error_Handler(void)
{
  __disable_irq();
  while (1);
}
