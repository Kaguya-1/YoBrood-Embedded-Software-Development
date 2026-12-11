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

 //defines for debugging
#define DEBUG_LOGIC_LAYER 0

#ifdef DEBUG_LOGIC_LAYER
    #define TEST_CALLS 0

#endif

//define for the expected parameter count for each command
#define LINE_PARAM_COUNT 7
#define RECT_PARAM_COUNT 7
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

//define/enum for struct between front and logic layer
#define MAX_STR_PARAM_LENGTH 256

//typedefs
typedef struct
{
    const char* command_name;
    int expected_param_count;
    int error_code;
    int (*callAPI_function)(const char [][MAX_STR_PARAM_LENGTH]);
} ValidationLUT_t;

typedef enum
{
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_WHITE,
    COLOR_BLACK,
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
    const char* color_name;
    Color_t color_enum;
} ColorLookup_t;

typedef struct
{
    const char* font_name;
    Font_t font_enum;
} FontLookup_t;

typedef struct
{
    const char* font_style_name;
    FontStyle_t font_style_enum;
} FontStyleLookup_t;

//function prototypes for logic layer
int LOGIC_data_validation(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH], int parameter_count);
int LOGIC_APIcommand_line(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_rect(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_text(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_bitmap(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_clearscreen(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
int LOGIC_APIcommand_wait(const char [][MAX_COMMAND_ARRAY_WORD_LENGTH]);
// int LOGIC_APIcommand_repeat(const char [][MAX_STR_PARAM_LENGTH]);
// int LOGIC_APIcommand_circle(const char [][MAX_STR_PARAM_LENGTH]);
// int LOGIC_APIcommand_figure(const char [][MAX_STR_PARAM_LENGTH]);
int LOGIC_color_lookup(const char* color_name);
int LOGIC_font_lookup(const char* font_input);
int LOGIC_font_style_lookup(const char* font_style_input);

#ifdef TEST_CALLS
    int LOGIC_run_test(void);
#endif