#include "front_layer.h"

unsigned char uart2_char;
char uart2_char_buffer [MAX_BUFFER_LENGTH];
char command_array[MAX_COMMAND_ARRAY1_LEGNTH][MAX_COMMAND_ARRAY2_LENGHT][MAX_COMMAND_ARRAY3_LENGHT];
int uart2_received = 0;

void FRONT_uart_readAndSave(void){
    static int buffer_pos = 0;

    uart2_char_buffer[buffer_pos] = uart2_char;

    if (uart2_char_buffer[buffer_pos] == LFEED){
			uart2_char_buffer[buffer_pos] = 0;
			uart2_received = 1;
            buffer_pos++;
    }
    else if (buffer_pos == MAX_BUFFER_LENGTH) // at the maximum buffer length, start at 0 again
	{
		//uart2_char_buffer[++buffer_pos] = '\0';       // first, skip to last position, then close string
        buffer_pos = 0;
	}
    else {
        buffer_pos++;
    }
}

void FRONT_command_parse(char* buffer){
    
    // 
    // char   *tok = ",";  // token if command is more than 1 char
    
}