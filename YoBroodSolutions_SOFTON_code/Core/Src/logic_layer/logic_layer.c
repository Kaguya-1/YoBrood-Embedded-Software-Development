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
 #include "EE_API.h"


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



static const int validationLUT_size = sizeof(validationLUT) / sizeof(validationLUT[0]);    //define size of the LUT for readability later

// Validate the data received from the front layer
int LOGIC_data_validation(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH], int parameter_count)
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
int LOGIC_APIcommand_line(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        X1_PARAM,
        Y1_PARAM,
        X2_PARAM,
        Y2_PARAM,
        COLOR_PARAM,
        THICKNESS_PARAM
    };

    for(int i = X1_PARAM; i < LINE_PARAM_COUNT; i++)
    {
        if(!LOGIC_param_isInt(data[i]) && i != COLOR_PARAM) //check if the parameter is a number, except for the color parameter
            return 214; //return error code for invalid parameter type
    }
    
    int x1 = atoi(data[X1_PARAM]);
    int y1 = atoi(data[Y1_PARAM]);
    int x2 = atoi(data[X2_PARAM]);
    int y2 = atoi(data[Y2_PARAM]);

    int color = LOGIC_color_lookup(data[COLOR_PARAM]);
    if (color == 211) //check if the color lookup returned an error code
        return 211; //return error code for unknown color

    int thickness = atoi(data[THICKNESS_PARAM]);

    int reserved = 0; //reserved for future use, currently not used

    API_draw_line(x1, y1, x2, y2, color, thickness, reserved); //call the API function to draw the line with the transformed data

    // Store the command in the command storage
    return 0;
}

int LOGIC_APIcommand_rect(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        X_PARAM,
        Y_PARAM,
        WIDTH_PARAM,
        HEIGHT_PARAM,
        COLOR_PARAM,
        FILLED_PARAM
    };

    for(int i = X_PARAM; i < RECT_PARAM_COUNT; i++)
    {
        if(!LOGIC_param_isInt(data[i]) && i != COLOR_PARAM) //check if the parameter is a number, except for the color parameter
            return 214; //return error code for invalid parameter type
    }

    int x = atoi(data[X_PARAM]);
    int y = atoi(data[Y_PARAM]);
    int width = atoi(data[WIDTH_PARAM]);
    int height = atoi(data[HEIGHT_PARAM]);

    int color = LOGIC_color_lookup(data[COLOR_PARAM]);
    if (color == 211) //check if the color lookup returned an error code
        return 211; //return error code for unknown color

    int filled = 0;
    if (LOGIC_LUT_helper(data[FILLED_PARAM], "0"))
        filled = 0;
    else if (LOGIC_LUT_helper(data[FILLED_PARAM], "1"))
        filled = 1;
    else
        return 215; //return error code for invalid filled parameter

    int reserved1 = 0; //reserved for future use, currently not used
    int reserved2 = 0; //reserved for future use, currently not used

    API_draw_rectangle(x, y, width, height, color, filled, reserved1, reserved2); //call the API function to draw the rectangle with the transformed data

    return 0;
}

int LOGIC_APIcommand_text(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        X_PARAM,
        Y_PARAM,
        TEXT_STRING_PARAM,
        COLOR_PARAM,
        FONT_NAME_PARAM,
        FONT_SIZE_PARAM,
        FONT_STYLE_PARAM
    };

    for(int i = X_PARAM; i < TEXT_PARAM_COUNT; i++)
    {
        if(!LOGIC_param_isInt(data[i]) && i != COLOR_PARAM && i != FONT_SIZE_PARAM && i != FONT_STYLE_PARAM && i != TEXT_STRING_PARAM) //check if the parameter is a number, except for the color and font size parameters
            return 214; //return error code for invalid parameter type
    }

    int x = atoi(data[X_PARAM]);
    int y = atoi(data[Y_PARAM]);
    char* text = data[TEXT_STRING_PARAM];

    int color = LOGIC_color_lookup(data[COLOR_PARAM]);
    if (color == 211) //check if the color lookup returned an error code
        return 211; //return error code for unknown color

    int font = LOGIC_font_lookup(data[FONT_NAME_PARAM]);
    if (font == 212) //check if the font lookup returned an error code
        return 212; //return error code for unknown font

    int font_size = atoi(data[FONT_SIZE_PARAM]);

    int font_style = LOGIC_font_style_lookup(data[FONT_STYLE_PARAM]);
    if (font_style == 213) //check if the font style lookup returned an error code
        return 213; //return error code for unknown font style
    
    int reserved = 0; //reserved for future use, currently not used

    //API_draw_text(x, y, text, color, font, font_size, font_style, reserved); //call the API function to draw the text with the transformed data

    return 0;
}

int LOGIC_APIcommand_bitmap(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        X_PARAM,
        Y_PARAM,
        NR_PARAM
    };

    for(int i = NR_PARAM; i < BITMAP_PARAM_COUNT; i++)
    {
        if(!LOGIC_param_isInt(data[i])) //check if the parameter is a number, except for the color parameter
            return 214; //return error code for invalid parameter type
    }

    int x = atoi(data[X_PARAM]);
    int y = atoi(data[Y_PARAM]);
    int nr = atoi(data[NR_PARAM]);

    //API_draw_bitmap(x, y, nr); //call the API function to draw the bitmap with the transformed data

    return 0;
}

int LOGIC_APIcommand_clearscreen(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        COLOR_PARAM
    };

    int color = LOGIC_color_lookup(data[COLOR_PARAM]);
    if (color == 211) //check if the color lookup returned an error code
        return 211; //return error code for unknown color

    API_clearscreen(color); //call the API function to clear the screen

    return 0;
}

int LOGIC_APIcommand_wait(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        TIME_PARAM
    };

    if(!LOGIC_param_isInt(data[TIME_PARAM])) //check if the parameter is a number
        return 214; //return error code for invalid parameter type

    int time = atoi(data[TIME_PARAM]);

    //API_wait(time); //call the API function to wait

    return 0;
}

int LOGIC_APIcommand_repeat(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        PAST_COMMAND_COUNT_PARAM,
        REPEAT_COUNT_PARAM
    };

    for(int i = PAST_COMMAND_COUNT_PARAM; i < REPEAT_PARAM_COUNT; i++)
    {
        if(!LOGIC_param_isInt(data[i])) //check if the parameter is a number
            return 214; //return error code for invalid parameter type
    }

    int command_count = atoi(data[PAST_COMMAND_COUNT_PARAM]); //convert the second parameter to an integer for the number of previous commands to repeat
    int repeat = atoi(data[REPEAT_COUNT_PARAM]); //convert the third parameter to an integer for the repeat count

    int reserved = 0; //reserved for future use, currently not used

    //API_repeat_commands(command_count, repeat, reserved); //call the API function to repeat the previous commands
}

int LOGIC_APIcommand_circle(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        X_PARAM,
        Y_PARAM,
        RADIUS_PARAM,
        COLOR_PARAM,
    };

    for(int i = X_PARAM; i < CIRCLE_PARAM_COUNT; i++)
    {
        if(!LOGIC_param_isInt(data[i]) && i != COLOR_PARAM) //check if the parameter is a number, except for the color parameter
            return 214; //return error code for invalid parameter type
    }

    int x = atoi(data[X_PARAM]);
    int y = atoi(data[Y_PARAM]);
    int radius = atoi(data[RADIUS_PARAM]);

    int color = LOGIC_color_lookup(data[COLOR_PARAM]);
    if (color == 211) //check if the color lookup returned an error code
        return 211; //return error code for unknown color
    
    int reserved = 0; //reserved for future use, currently not used

    //API_draw_circle(x, y, radius, color, reserved); //call the API function to draw the circle with the transformed data
}

int LOGIC_APIcommand_figure(char data[][MAX_COMMAND_ARRAY_WORD_LENGTH])
{
    enum 
    {
        COMMAND_NAME,
        X_PARAM,
        Y_PARAM,
        X2_PARAM,
        Y2_PARAM,
        X3_PARAM,
        Y3_PARAM,
        X4_PARAM,
        Y4_PARAM,
        X5_PARAM,
        Y5_PARAM,
        COLOR_PARAM,

    };

    for(int i = X_PARAM; i < FIGURE_PARAM_COUNT; i++)
    {
        if(!LOGIC_param_isInt(data[i]) && i != COLOR_PARAM) //check if the parameter is a number, except for the color parameter
            return 214; //return error code for invalid parameter type
    }

    int x = atoi(data[X_PARAM]);
    int y = atoi(data[Y_PARAM]);
    int x2 = atoi(data[X2_PARAM]);
    int y2 = atoi(data[Y2_PARAM]);
    int x3 = atoi(data[X3_PARAM]);
    int y3 = atoi(data[Y3_PARAM]);
    int x4 = atoi(data[X4_PARAM]);
    int y4 = atoi(data[Y4_PARAM]);
    int x5 = atoi(data[X5_PARAM]);
    int y5 = atoi(data[Y5_PARAM]);

    int color = LOGIC_color_lookup(data[COLOR_PARAM]);
    if (color == 211) //check if the color lookup returned an error code
        return 211; //return error code for unknown color

    int reserved = 0; //reserved for future use, currently not used

    //API_draw_figure(x, y, x2, y2, x3, y3, x4, y4, x5, y5, color, reserved); //call the API function to draw the figure with the transformed data
}

int LOGIC_color_lookup(char* color_input)
{
    if (color_input == NULL)
        return 211;

    static ColorLookup_t colorLookup[] = 
    {
        {"zwart", COLOR_BLACK},
        {"rood", COLOR_RED},
        {"groen", COLOR_GREEN},
        {"blauw", COLOR_BLUE},
        {"cyaan", COLOR_CYAN},
        {"magenta", COLOR_MAGENTA},
        {"geel", COLOR_YELLOW},
        {"lichtrood", COLOR_LIGHTRED},
        {"lichtgroen", COLOR_LIGHTGREEN},
        {"lichtblauw", COLOR_LIGHTBLUE},
        {"lichtcyaan", COLOR_LIGHTCYAN},
        {"lichtmagenta", COLOR_LIGHTMAGENTA},
        {"bruin", COLOR_BROWN},
        {"geel", COLOR_YELLOW},
        {"grijs", COLOR_GRAY},
        {"wit", COLOR_WHITE},
        {"lichtsaliegroen", COLOR_LIGHTSAGEGREEN}
    };


    for(int i = 0; i < COLOR_COUNT; i++)
    {
        if(LOGIC_LUT_helper(color_input, colorLookup[i].color_name))
            return colorLookup[i].color_enum;
    }
    return 211; // give an error code for unknown color
}

int LOGIC_font_lookup(char* font_input)
{
    if (font_input == NULL)
        return 212;

    static FontLookup_t fontLookup[] = 
    {
        {"arial", FONT_ARIAL},
        {"verdana", FONT_TIMES_NEW_ROMAN},
        {"times", FONT_COURIER_NEW}
    };

    for(int i = 0; i < FONT_COUNT; i++)
    {
        if(LOGIC_LUT_helper(font_input, fontLookup[i].font_name))
            return fontLookup[i].font_enum;
    }
    return 212; // give an error code for unknown font
}

int LOGIC_font_style_lookup(char* font_style_input)
{
    if (font_style_input == NULL)
        return 213;

    static FontStyleLookup_t fontStyleLookup[] = 
    {
        {"normaal", FONT_STYLE_NORMAL},
        {"vet", FONT_STYLE_THICK},
        {"cursief", FONT_STYLE_ITALIC}
    };

    for(int i = 0; i < FONT_STYLE_COUNT; i++)
    {
        if(LOGIC_LUT_helper(font_style_input, fontStyleLookup[i].font_style_name))
            return fontStyleLookup[i].font_style_enum;
    }
    return 213; // give an error code for unknown font style
}

bool LOGIC_LUT_helper(char* input, char* target)
{
    if (input == NULL || target == NULL)
        return false;

    while (*input != '\0' && isspace((unsigned char)*input)) // Skip leading whitespace
        input++;

    size_t length = strlen(input);
    while (length > 0 && isspace((unsigned char)input[length - 1])) // Skip trailing whitespace
        length--;
    
    return (length == strlen(target) && strncmp(input, target, length) == 0); //check if length of input matches target and if the strings are equal
}

bool LOGIC_param_isInt(const char* str)
{
    if (str == NULL || *str == '\0')
        return false;

    bool digit_detected = false; // Flag to check if at least one digit is present

    while (*str)
    {
        if (!isdigit((unsigned char)*str) && !isspace((unsigned char)*str))
            return false;
        else if (isdigit((unsigned char)*str))
            digit_detected = true;
        str++;
    }
    if (!digit_detected) //check if at least one digit was detected
        return false;

    digit_detected = false; //reset the digit_detected flag for the next iteration
    return true;
}