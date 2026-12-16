#include "main.h"

#define MAX_BUFFER_LENGTH 2000
#define MAX_COMMAND_ARRAY_WORD_LENGTH 80
#define MAX_COMMAND_ARRAY_LINE_LENGTH 12
#define MAX_COMMAND_ARRAY_SENTENCES_LENGTH 50
#define LFEED 10
#define END_OF_COMMAND 0
#define UART_RETURN_LINE 13

extern UART_HandleTypeDef huart2;
extern unsigned char uart2_char; 
extern int finish;
extern char uart2_char_buffer [MAX_BUFFER_LENGTH];
extern int uart2_received;
extern int data_ready;
extern int woord_aantal;

void MX_USART2_UART_Init(void);
void FRONT_uart_readAndSave(void);
int FRONT_command_parse(char* buffer);
int FRONT_data_callLOGIC(void);