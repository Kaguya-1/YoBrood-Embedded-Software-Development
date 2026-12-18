/** ==================================================================================== 
 * @file logic_layer.h                                                             
 * @author C.Fletcher                                  
 * @date 23-11-2026              
 * @version a0.1
 *                                                                                      
 * @brief header for the logic layer, contains all of the logic functions for the program
 * @attention Is currently being worked on, not ready for use                                              
 *==================================================================================== */

 #include "main.h"
 #include "front_layer.h"
 #include <string.h>
 #include <stdlib.h>
 #include <stdbool.h>
 #include <ctype.h>

 //defines for debugging
#define DEBUG_LOGIC_LAYER 0

#if DEBUG_LOGIC_LAYER == 1
    #define TEST_CALLS 0

#endif

//define for the expected parameter count for each command
#define LINE_PARAM_COUNT 8
#define RECT_PARAM_COUNT 9
#define TEXT_PARAM_COUNT 8
#define BITMAP_PARAM_COUNT 4
#define CLEARSCREEN_PARAM_COUNT 2
#define WAIT_PARAM_COUNT 2
#define REPEAT_PARAM_COUNT 3
#define CIRCLE_PARAM_COUNT 5
#define FIGURE_PARAM_COUNT 12

#define LINE_COLOR_PARAM_INDEX 5
#define RECT_COLOR_PARAM_INDEX 5
#define TEXT_COLOR_PARAM_INDEX 3
#define CIRCLE_COLOR_PARAM_INDEX 4

#define TEXT_FONT_PARAM_INDEX 5

#define TEXT_STRING_PARAM_INDEX 4

#define MAX_COMMAND_REPEAT_COUNT 3

//typedefs
typedef struct
{
    char* command_name;
    int expected_param_count;
    int error_code;
    int (*callAPI_function)(char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
} ValidationLUT_t;

typedef enum
{
    COLOR_BLACK,
    COLOR_BLUE,
    COLOR_LIGHTBLUE,
    COLOR_GREEN,
    COLOR_LIGHTGREEN,
    COLOR_CYAN,
    COLOR_LIGHTCYAN,
    COLOR_RED,
    COLOR_LIGHTRED,
    COLOR_MAGENTA,
    COLOR_LIGHTMAGENTA,
    COLOR_BROWN,
    COLOR_YELLOW,
    COLOR_GRAY,
    COLOR_WHITE,
    COLOR_LIGHTSAGEGREEN,
    COLOR_COUNT
} Color_t;

typedef enum
{
    FONT_ARIAL,
    FONT_TIMES_NEW_ROMAN,
    FONT_COURIER_NEW,
    FONT_COUNT
} Font_t;

typedef enum
{
    FONT_STYLE_NORMAL,
    FONT_STYLE_THICK,
    FONT_STYLE_ITALIC,
    FONT_STYLE_COUNT
} FontStyle_t;


typedef struct
{
    char* color_name;
    Color_t color_enum;
} ColorLookup_t;

typedef struct
{
    char* font_name;
    Font_t font_enum;
} FontLookup_t;

typedef struct
{
    char* font_style_name;
    FontStyle_t font_style_enum;
} FontStyleLookup_t;

//function prototypes for logic layer
int LOGIC_data_validation(char [][MAX_COMMAND_ARRAY_WORD_LENGTH], int parameter_count);
int LOGIC_APIcommand_line(char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_rect(char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_text(char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_bitmap(char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_clearscreen(char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_wait(char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_repeat(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
// int LOGIC_APIcommand_circle(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
// int LOGIC_APIcommand_figure(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_color_lookup(char* color_name);
int LOGIC_font_lookup(char* font_input);
int LOGIC_font_style_lookup(char* font_style_input);
bool LOGIC_LUT_helper(char* input, char* target);
bool LOGIC_param_isInt(const char* str);

#ifdef TEST_CALLS
    int LOGIC_run_test(void);
#endif