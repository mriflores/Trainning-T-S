
#include "../Core/Inc/main.h"// just to avoid error not important
extern UART_HandleTypeDef  huart2; // just to avoid error not important
void UART2_Init(void){
     //High Level Init
    huart2.Instance =  USART2;
    huart2.Init.BaudRate=115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B ;
    huart2.Init.StopBits =UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.HwFlowCtl =UART_HWCONTROL_NONE ;
    huart2.Init.Mode = UART_MODE_TX_RX;
    if(HAL_UART_Init(&huart2)!=HAL_OK){
        //Problem
        Error_Handler();
    }
    
}