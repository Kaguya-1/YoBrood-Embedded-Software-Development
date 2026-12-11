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
// int  parsed_word_count[MAX_COMMAND_ARRAY_SENTENCES_LENGTH];                        // aantal woorden per zin
// int  parsed_sentence_count;                                   // aantal zinnen in deze aanroep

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

/*
    Functie voor het verdelen van de bufferinhoud in het array

    checkt einde van de eerste zin, neemt de eerste zin en voor alles tot ',' overschrijven in array Line 1.
    Dit tot einde zin, dan volgende Sentence plekje en vanaf de pointer naar de volgende zin in het array.

    Nog toevoegen: Als einde buffer, dan weer bij eerste plekje beginnen?

*/

int FRONT_command_parse(char* buffer){

    int zin_index = 0; // om naar volgende zin te gaan
    int woord_index = 0;
    char *huidige_zin = buffer; // point naar het begin van de eerste zin in buffer
    // char doel_array[MAX_COMMAND_ARRAY_SENTENCES_LENGTH][MAX_COMMAND_ARRAY_LINE_LENGTH][MAX_COMMAND_ARRAY_WORD_LENGTH];  // 3D-array waar info in moet



    while (*huidige_zin != '\0' && zin_index < MAX_COMMAND_ARRAY_SENTENCES_LENGTH) {

        int zin_lengte = strlen(huidige_zin); //(Om STOMMMEEEE strtok \0 te vermijden) maakt zin_lengt zo groot tot \0 teken tegenkomt
        char *volgende_zin = huidige_zin + zin_lengte + 1;

        char *token = strtok(huidige_zin, ",");

        while (token != NULL && woord_index < MAX_COMMAND_ARRAY_LINE_LENGTH) {
            int i = 0; // Index voor de char aantal in de buffer
            int j = 0; // Index voor de char aantal in doel_array


            while (token[i] != '\0' && j < MAX_COMMAND_ARRAY_WORD_LENGTH-1) {
                command_array[zin_index][woord_index][j] = token[i];
                i++;
                j++;
            }

            command_array[zin_index][woord_index][j] = '\0';
            woord_index++;

            token = strtok(NULL, ",");
        }
        zin_index++;

        huidige_zin = volgende_zin;
    }

    woord_aantal = woord_index - 1;
    data_ready = 1;
    return 0;
}

int FRONT_data_callLOGIC(int woord_aantal){

    int error = LOGIC_data_validation(command_array[0],woord_aantal);
    return error;
}
