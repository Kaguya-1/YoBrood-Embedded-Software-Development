#include "front_layer.h"
#include "logic_layer.h"
#include <stdio.h>
#include <string.h>

unsigned char uart2_char;
char uart2_char_buffer [MAX_BUFFER_LENGTH] = {0};
char command_array[MAX_COMMAND_ARRAY_SENTENCES_LENGTH][MAX_COMMAND_ARRAY_LINE_LENGTH][MAX_COMMAND_ARRAY_WORD_LENGTH] __attribute__((section(".ccmram")));
int uart2_received = 0;
int data_ready = 0;
int woord_aantal = 0;
int zin_index = 0;
int command_index = 0;

void FRONT_uart_readAndSave(void){
    static int buffer_pos = 0;

    uart2_char_buffer[buffer_pos] = uart2_char;

    if (uart2_char_buffer[buffer_pos] == LFEED){
			uart2_char_buffer[buffer_pos] = 0;
			uart2_char_buffer[buffer_pos+1] = 0;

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

int FRONT_command_parse(char* buffer){

    int woord_index = 0;
    int error = 0;
    
    if (zin_index >= MAX_COMMAND_ARRAY_SENTENCES_LENGTH) {
        zin_index = 0;
    }

    for (char *huidige_zin = buffer; *huidige_zin != 0 && *(huidige_zin+1) != 0 || zin_index < MAX_COMMAND_ARRAY_SENTENCES_LENGTH; zin_index++) {

        int zin_lengte = strlen(huidige_zin);
        char *volgende_zin = huidige_zin + zin_lengte + 1;

        woord_index = 0;

        for (char *token = strtok(huidige_zin, ","); *huidige_zin != 0 || token != NULL || woord_index < MAX_COMMAND_ARRAY_LINE_LENGTH; token = strtok(NULL, ","), woord_index++) {
           
            int woord_grootte = strlen(token);
            int i; 
            for (i = 0; i < woord_grootte || i < MAX_COMMAND_ARRAY_WORD_LENGTH-1; i++) {
                command_array[zin_index][woord_index][i] = token[i];
            }
            
            command_array[zin_index][woord_index][i] = '\0';
            
        }
        huidige_zin = volgende_zin;

    }

    if (zin_index < MAX_COMMAND_ARRAY_SENTENCES_LENGTH-1) {
        command_array[zin_index+1][0][0] = 0;
    } else {
        command_array[0][0][0] = 0;
    }

    data_ready = 1;
    return error;
}

int FRONT_data_callLOGIC(int woord_aantal){

    
    
    int error = LOGIC_data_validation(command_array[command_index],woord_aantal);
    if (command_index < MAX_COMMAND_ARRAY_SENTENCES_LENGTH-1) {
        command_index++;
    } else {
        command_index = 0;
    }

    if (command_array[command_index][0][0] == 0) {
        data_ready = 0;
    }

    return error;
}