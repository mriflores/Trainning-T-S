#include "main.h"

UART_HandleTypeDef huart2;

const char *user_data="Hello world \r\n";

int main(void){
   
    //To be completed
    SystemClockConfig();
    UART2_Init();
    
    HAL_UART_Transmit(&huart2, (uint8_t *)user_data, strlen((char*)user_data),HAL_MAX_DELAY);

    while(1);    

    return 0; 
}

void SystemClockConfig(void){
     //To be completed

}
void UART2_Init(void){
    //To be completed

}

void Error_Handler(void){
    while(1);
}

