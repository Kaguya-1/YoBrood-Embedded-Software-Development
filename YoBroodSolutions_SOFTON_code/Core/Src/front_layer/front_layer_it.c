#include "front_layer.h"

// usart2_IRQhandler
// usart2_Rxcpltcallback

void USART2_IRQHandler(void)
{

  HAL_UART_IRQHandler(&huart2);
 
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART2) /// Receive data from usart/terminal
	{
		HAL_UART_Receive_IT(&huart2, &uart2_char, 1); // Receive one byte in interrupt mode
		FRONT_uart_readAndSave();
	}

}