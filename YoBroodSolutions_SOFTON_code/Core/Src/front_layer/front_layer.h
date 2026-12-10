#include "main.h"

#define MAX_BUFFER_LENGTH 2000
#define MAX_COMMAND_ARRAY1_LEGNTH 100
#define MAX_COMMAND_ARRAY2_LENGHT 100
#define MAX_COMMAND_ARRAY3_LENGHT 100
#define LFEED 10

extern UART_HandleTypeDef huart2;
extern unsigned char uart2_char; 
extern int finish;
extern char uart2_char_buffer [MAX_BUFFER_LENGTH];
extern int uart2_received;

void MX_USART2_UART_Init(void);
void FRONT_uart_readAndSave(void);
// void FRONT_command_parse(char* s);
