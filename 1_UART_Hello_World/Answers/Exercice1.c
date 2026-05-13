#include "main.h"

extern UART_HandleTypeDef  huart2;
const char *user_data="Hello wolrd \r\n";

int main(void){
   
    HAL_Init(); //<--Answer
    SystemClockConfig();
    UART2_Init();
    
    HAL_UART_Transmit(&huart2, (uint8_t *)user_data, strlen((char*)user_data),HAL_MAX_DELAY);

    while(1);    

    return 0; 
}
