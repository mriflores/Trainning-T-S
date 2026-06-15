#include "main.h"


TIM_HandleTypeDef htim10;

UART_HandleTypeDef huart2;

void SystemClock_Config(void);
static void GPIO_Init(void);
static void TIM10_Init(void);


int main(void)
{

  HAL_Init();

  SystemClock_Config();

  GPIO_Init();
  TIM10_Init();
 /*Question 2*/
  ________________(&htim10);

  while (1){
      
        while(!(TIM10->SR & ________________));
         
        TIM10->SR = ________________;
        
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);

  }
}


void SystemClock_Config(void)
{
}

static void TIM10_Init(void)
{
  /*Question 1 :*/
  htim10.Instance = ___________________;
  htim10 
  htim10
  htim10
  if (HAL_TIM_Base_Init(&htim10) != HAL_OK)
  {
    Error_Handler();
  }
  
}
static void GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);
}

void Error_Handler(void)
{
  __disable_irq();
  while (1);
}
