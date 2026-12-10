/*
 logic_layer.c
 By C.Fletcher

 I get a 2d array of chars from front layer.
 I need to validate the data has the correct number of parameters.
 I find the datatype of the parameters and store them in a struct.
 I call the API func
 */

 #include "main.h"
 #include "logic_layer.h"
 #include <string.h>
 #include <stdlib.h>

//lookup table containing the command name, expected parameter count, error code for incorrect parameter count, and the function pointer to the API function for each command
static const ValidationLUT_t validationLUT[] = 
{
    {"lijn", LINE_PARAM_COUNT, 201, LOGIC_APIcommand_line},
    {"rechthoek", RECT_PARAM_COUNT, 202, LOGIC_APIcommand_rect},
    {"tekst", TEXT_PARAM_COUNT, 203, LOGIC_APIcommand_text},
    {"bitmap", BITMAP_PARAM_COUNT, 204, LOGIC_APIcommand_bitmap},
    {"clearscreen", CLEARSCREEN_PARAM_COUNT, 205, LOGIC_APIcommand_clearscreen},
    {"wacht", WAIT_PARAM_COUNT, 206, LOGIC_APIcommand_wait},
    {"herhaal", REPEAT_PARAM_COUNT, 207, LOGIC_APIcommand_repeat},
    {"cirkel", CIRCLE_PARAM_COUNT, 208, LOGIC_APIcommand_circle},
    {"figuur", FIGURE_PARAM_COUNT, 209, LOGIC_APIcommand_figure}
};

#ifdef TEST_CALLS
    char test_data[LINE_PARAM_COUNT][MAX_STR_PARAM_LENGTH] = 
    {
        "lijn",
        "1",
        "1",
        "100",
        "100",
        "rood",
        "2"
    };

    LOGIC_data_validation(test_data, LINE_PARAM_COUNT);
#endif

static const int validationLUT_size = sizeof(validationLUT) / sizeof(validationLUT[0]);    //define size of the LUT for readability later

// Validate the data received from the front layer
int LOGIC_data_validation(const char data[][MAX_STR_PARAM_LENGTH], int parameter_count)
{
    if(parameter_count < 1)
        return 210; // No command provided

    // Loop through the validation LUT to find the command, then validate the parameter count and call the corresponding API function
    for(int i = 0; i < validationLUT_size; i++)
    {
        if(strcmp(data[0], validationLUT[i].command_name) == 0) //check if the command is in the LUT
        {
            if(parameter_count != validationLUT[i].expected_param_count)
                return validationLUT[i].error_code; //return error code for incorrect parameter count of specific command

            else
                return validationLUT[i].callAPI_function(data); //call the API function for the specific command
        }
    }
    return 200; // Unknown command
}

// Call the API function for drawing a line
int LOGIC_APIcommand_line(const char data[][MAX_STR_PARAM_LENGTH])
{
    int transformed_data[LINE_PARAM_COUNT - 1] = {0}; //array to hold the transformed data

    transformed_data[LINE_COLOR_PARAM_INDEX] = LOGIC_color_lookup(data[LINE_COLOR_PARAM_INDEX + 1]); //call the color lookup function to get the color enum for the color parameter
    if (transformed_data[LINE_COLOR_PARAM_INDEX] == 211) //check if the color lookup returned an error code
        return 211; //return error code for unknown color

    for (int i = 0; i < LINE_PARAM_COUNT - 1; i++)
    {
        if (i == LINE_COLOR_PARAM_INDEX)
           continue; //skip the color parameter, as it is a string and will be handled separately
        else
            transformed_data[i] = atoi(data[i + 1]); //convert the string parameter to an integer and store it in the transformed_data array

    }
    
    API_draw_line(transformed_data[0], transformed_data[1], transformed_data[2], transformed_data[3], transformed_data[4], transformed_data[5]); //call the API function to draw the line with the transformed data

    return 0;
}

int LOGIC_APIcommand_rect(const char data[][MAX_STR_PARAM_LENGTH])
{
    int transformed_data[RECT_PARAM_COUNT - 1] = {0}; //array to hold the transformed data

    transformed_data[RECT_COLOR_PARAM_INDEX] = LOGIC_color_lookup(data[RECT_COLOR_PARAM_INDEX + 1]); //call the color lookup function to get the color enum for the color parameter
    if (transformed_data[RECT_COLOR_PARAM_INDEX] == 211) //check if the color lookup returned an error code
        return 211; //return error code for unknown color

    for (int i = 0; i < RECT_PARAM_COUNT - 1; i++)
    {
        if (i == RECT_COLOR_PARAM_INDEX)
           continue; //skip the color parameter, as it is a string and will be handled separately
        else
            transformed_data[i] = atoi(data[i + 1]); //convert the string parameter to an integer and store it in the transformed_data array | !still have to find a way to validate
    }

    API_draw_rectangle(transformed_data[0], transformed_data[1], transformed_data[2], transformed_data[3], transformed_data[4], transformed_data[5]); //call the API function to draw the rectangle with the transformed data

    return 0;
}

// int LOGIC_APIcommand_text(const char data[][MAX_STR_PARAM_LENGTH])
// {
//     int transformed_data[TEXT_PARAM_COUNT - 2] = {0}; //array to hold the transformed data, -2 because the text string is not transformed to an integer and is handled separately

//     transformed_data[TEXT_COLOR_PARAM_INDEX] = LOGIC_color_lookup(data[TEXT_COLOR_PARAM_INDEX + 1]); //call the color lookup function to get the color enum for the color parameter
//     if (transformed_data[TEXT_COLOR_PARAM_INDEX] == 211) //check if the color lookup returned an error code
//         return 211; //return error code for unknown color

//     transformed_data[TEXT_FONT_PARAM_INDEX] = LOGIC_font_lookup(data[TEXT_FONT_PARAM_INDEX + 1]); //call the font lookup function to get the font enum for the font parameter
//     if (transformed_data[TEXT_FONT_PARAM_INDEX] == 212) //check if the font lookup returned an error code
//         return 212; //return error code for unknown font

//     const char* text_string = data[TEXT_STRING_PARAM_INDEX + 1]; //get the text string parameter

//     for (int i = 0; i < TEXT_PARAM_COUNT - 1; i++)
//     {
//         if (i == TEXT_COLOR_PARAM_INDEX || i == TEXT_FONT_PARAM_INDEX || i == TEXT_STRING_PARAM_INDEX)
//            continue; //skip the color and font parameters, as they are strings and will be handled separately
//         else
//             transformed_data[i] = atoi(data[i + 1]); //convert the string parameter to an integer and store it in the transformed_data array | !still have to find a way to validate
//     }

//     //API_draw_text(transformed_data[0], transformed_data[1], text_string, transformed_data[2], transformed_data[3]); //call the API function to draw the text with the transformed data

//     return 0;
// }

// int LOGIC_APIcommand_bitmap(const char data[][MAX_STR_PARAM_LENGTH])
// {
//     int transformed_data[BITMAP_PARAM_COUNT - 1] = {0}; //array to hold the transformed data

//     for (int i = 0; i < BITMAP_PARAM_COUNT - 1; i++)
//         transformed_data[i] = atoi(data[i + 1]); //convert the string parameter to an integer and store it in the transformed_data array | !still have to find a way to validate

//     //API_draw_bitmap(transformed_data[0], transformed_data[1], transformed_data[2]); //call the API function to draw the bitmap with the transformed data
//     return 0;
// }

// int LOGIC_APIcommand_clearscreen(const char data[][MAX_STR_PARAM_LENGTH])
// {
//     int transformed_data = 0;
//     transformed_data = LOGIC_color_lookup(data[CLEARSCREEN_PARAM_COUNT - 1]); //call the color lookup function to get the color enum for the color parameter
//     if (transformed_data == 211) //check if the color lookup returned an error code
//         return 211; //return error code for unknown color
//     //API_clear_screen(transformed_data); //call the API function to clear the screen
//     return 0;
// }

// int LOGIC_APIcommand_wait(const char data[][MAX_STR_PARAM_LENGTH])
// {
//     int transformed_data = 0;
//     transformed_data = atoi(data[WAIT_PARAM_COUNT - 1]); //convert the string parameter to an integer and store it in the transformed_data variable | !still have to find a way to validate
//     //API_wait(transformed_data); //call the API function to wait
//     return 0;
// }

Color_t LOGIC_color_lookup(const char* color_input)
{
    static const ColorLookup_t colorLookup[] = 
    {
        {"rood", COLOR_RED},
        {"groen", COLOR_GREEN},
        {"blauw", COLOR_BLUE},
        {"wit", COLOR_WHITE},
        {"zwart", COLOR_BLACK}
    };


    for(int i = 0; i < COLOR_COUNT - 1; i++)
    {
        if(strcmp(color_input, colorLookup[i].color_name) == 0)
            return colorLookup[i].color_enum;
    }
    return 211; // give an error code for unknown color
}

// Font_t LOGIC_font_lookup(const char* font_input)
// {
//     static const FontLookup_t fontLookup[] = 
//     {
//         {"normaal", FONT_NORMAL},
//         {"vet", FONT_THICK},
//         {"cursief", FONT_CURSIVE}
//     };

//     for(int i = 0; i < FONT_COUNT - 1; i++)
//     {
//         if(strcmp(font_input, fontLookup[i].font_name) == 0)
//             return fontLookup[i].font_enum;
//     }
//     return 212; // give an error code for unknown font
// }