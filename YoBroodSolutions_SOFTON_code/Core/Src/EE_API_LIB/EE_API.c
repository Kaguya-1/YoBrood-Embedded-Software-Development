/** ==================================================================================== 
 * @file EE_API.c                                                             
 * @author K.vijlbrief                                     
 * @date 13-11-2026              
 * @version a0.1
 *                                                                                      
 * @brief EE API VGA driver source file, contains all the logic that is used to write 
 * @attention Is currently being worked on, not ready for use                                              
 *==================================================================================== */

// Dit is echt een druiventest met die branch enzo


 // Rest of the includes for the global libraries
 #include "main.h"
 #include "EE_API.h"
 // Must be included for now, because we are still using system_error_handler
 #include "SYSTEM_drivers.h"
#include "stm32f407xx.h"
#include "stm32f4xx_hal_cortex.h"
#include "stm32f4xx_hal_dma.h"
#include "stm32f4xx_hal_tim.h"

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
DMA_HandleTypeDef hdma_tim1_up;

uint8_t VGA_RAM1[(VGA_DISPLAY_X+1)*VGA_DISPLAY_Y] = {255};

VGA_t VGA = {0};

void API_Init(void)
{

  VGA.hsync_cnt = 0;
  VGA.start_adr = (uint32_t)&VGA_RAM1[0];

  MX_DMA_Init();
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();

  hdma_tim1_up.XferCpltCallback = VGA_framebufferLine_complete;

  VGA_LineCounter = 0;
  VGA_framebufferLine_arm(VGA_LineCounter);

  // Start channel 4 of timer 2, non-interrupt mode, this channel is connected to HSYNC
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);
  // Start channel 3 of timer 2, interrupt mode, this interrupt is used in code to start timer 1 and drive VSYNC
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
}

static const FontEntry fontTable[] =
{
  {FONT_NAME_CALIBRI, FONT_SIZE_8, FONT_STYLE_NORMAL, calibri_8ptDescriptors, calibri_8ptFontInfo, calibri_8ptBitmaps},
  {FONT_NAME_CALIBRI, FONT_SIZE_10, FONT_STYLE_NORMAL, calibri_10ptDescriptors, calibri_10ptFontInfo, calibri_10ptBitmaps}
};



int API_clearscreen(int color)
{
  uint16_t xp,yp;

  for(yp = 0; yp < VGA_DISPLAY_Y; yp++) {
    for(xp = 0; xp < VGA_DISPLAY_X; xp++) {
      API_internalcall_setpixel(xp, yp, color);
    }
    VGA_RAM1[(yp * (VGA_DISPLAY_X + 1)) + VGA_DISPLAY_X] = VGA_COLOR_BLACK;
  }

  return 0;
}


//--------------------------------------------------------------
// put one Pixel on the screen with one color
// Important : the last Pixel+1 from every line must be black
// This last pixel is used internally by the monitor to calibrate to 0V
// So that the next line of pixels has the correct 0V reference
//--------------------------------------------------------------
void API_internalcall_setpixel(uint16_t xp, uint16_t yp, uint8_t color)
{
  // Maybe consider marking this as an error for user feedback?
  if(xp >= VGA_DISPLAY_X)
    xp = 0;
  if(yp >= VGA_DISPLAY_Y)
    yp = 0;

  // Write pixel to ram
  VGA_RAM1[(yp * (VGA_DISPLAY_X + 1)) + xp] = color;
}

API_draw_text(int x_lup, int y_lup, int color, char *text, int fontname, int fontsize, int fontstyle, int reserved)
{
  // Voor elk stukje text moeten we de correcte dinges opzoeken dmv fontname, fontsize en fontstyle
  // fontsize moet een strcmp worden met de drie fonts
  // fontstyle moet een strcmp worden met 'normaal', 'cursief' of 'vet'
  // Voor elk karakter is er een breedte, dus voor het nieuwe karakter is de x coordinaat de breedte van het oude karakter plus waar het programma was gebleven
  // Y positie blijft altijd gelijk
  // Setpixel met de kleur, we doen een bittest om te kijken of het een 1 of een 0 is, dus de struct als een mask beschouwen
  // En dan setpixel als de mask 1 is

  // Sowieso moet er een LUT komen die de rauwe ascii waardes linkt aan de juiste karakters

  // Dus stap 1 wordt LUT om te kijken welk karakter we willen tekenen
  // Stap 2 is kijken welke fontstyle, fontsize en fontname we hebben, fontname dmv strcmp met 'normaal', 'cursief' of 'vet'
  // Stap 3 is deze info invullen en maybe een switch case of if statement doen om de juiste array aan te roepen
  // Stap 4 is itereren door de array obv de beginpositie en hoe lang deze duurt obv van de char width

     uint8_t name;
   uint8_t size;
   uint8_t style;
   const FONT_INFO* bitmapLocationLUT;
   const FONT_CHAR_INFO* fontDescriptor;
   const uint8_t* bitmaps;

  int CharArrayOffset = 0;
  int CharWidth = 0;
  int* CharArrayLocation = 0;

  int count = sizeof(fontTable) / sizeof(fontTable[0]);
  for(int i = 0; i < count; i++)
  {
    if(fontTable[i].name == name && fontTable[i].size == size && fontTable[i].style == style)
    {
      CharArrayOffset = fontTable[i].bitmapLocationLUT[CharToDisplay][0];
      CharWidth = fontTable[i].bitmapLocationLUT[CharToDisplay][1];
      CharArrayLocation = fontTable[i].bitmaps[CharArrayOffset];
    }
  }

  



  fontstyle
 0 = normaal
 1 = vet
 2 = cursief

 fontsize
 spreekt voorzich
 0 = 8
 1 = 10
 2 = 12
 3 = 14
 etc.

 fontname
 0 = calibri
 1 = consolas
 2 = blackadder ITC

 
  if(fontname == FONT_NAME_CALIBRI && fontsize == FONT_SIZE_8 && fontstyle == FONT_STYLE_NORMAL)
    extern const uint8_t calibri_8ptBitmaps[];
  if(fontname == FONT_NAME_CALIBRI && fontsize == FONT_SIZE_10 && fontstyle == FONT_STYLE_NORMAL)
    extern const uint8_t calibri_10ptBitmaps[];
  if(fontname == FONT_NAME_CALIBRI && fontsize == FONT_SIZE_12 && fontstyle == FONT_STYLE_NORMAL)
    extern const uint8_t calibri_12ptBitmaps[];

    extern const uint8_t calibri_8ptBoldBitmaps[];
    extern const uint8_t calibri_10ptBoldBitmaps[];
    extern const uint8_t calibri_12ptBoldBitmaps[];
    extern const uint8_t calibri_8ptItalicBitmaps[];
    extern const uint8_t calibri_10ptItalicBitmaps[];
    extern const uint8_t calibri_12ptItalicBitmaps[];
    extern const uint8_t consolas_8ptBitmaps[]; 
    extern const uint8_t consolas_10ptBitmaps[];
    extern const uint8_t consolas_12ptBitmaps[];
    extern const uint8_t consolas_8ptBoldBitmaps[];
    extern const uint8_t consolas_10ptBoldBitmaps[];
    extern const uint8_t consolas_12ptBoldBitmaps[];
    extern const uint8_t consolas_8ptItalicBitmaps[];
    extern const uint8_t consolas_10ptItalicBitmaps[];
    extern const uint8_t consolas_12ptItalicBitmaps[];
    extern const uint8_t blackadderITC_8ptBitmaps[];
    extern const uint8_t blackadderITC_10ptBitmaps[];
    extern const uint8_t blackadderITC_12ptBitmaps[];
    extern const uint8_t blackadderITC_14ptBitmaps[];
    extern const uint8_t blackadderITC_8ptBoldBitmaps[];
    extern const uint8_t blackadderITC_10ptBoldBitmaps[];
    extern const uint8_t blackadderITC_12ptBoldBitmaps[];
    extern const uint8_t blackadderITC_14ptBoldBitmaps[];
    extern const uint8_t blackadderITC_8ptItalicBitmaps[];
    extern const uint8_t blackadderITC_10ptItalicBitmaps[];
    extern const uint8_t blackadderITC_12ptItalicBitmaps[];
    extern const uint8_t blackadderITC_14ptItalicBitmaps[];


  int CharToDraw = API_ascii_determine((int)text)

  



}

int API_draw_rectangle(int x, int y, int width, int height, int color, int filled, int reserved, int reserved2)
{
  int error_code = 0;

  // We draw the lines of the rectangle with API_draw_line
  // First we start with the upper left coordinate, and then draw the rest of the lines clockwise
  error_code = API_draw_line(x, y, x + width, y, color, 1, 0);
  error_code = API_draw_line(x + width, y, x + width, y + height, color, 1, 0);
  error_code = API_draw_line(x + width, y + height, x, y + height, color, 1, 0);
  error_code = API_draw_line(x, y + height, x, y, color, 1, 0);

  // If a filled rectangle is being requested, we iterate over every pixel that needs to be coloured
  // Starting with the y and x coordinates, and counting until (coordinate + requested height and/or width)
  if(filled == 1)
  {
    for(int yp = y; yp < y + height; yp++)
    {
      for(int xp = x; xp < x + width; xp++)
      {
        API_internalcall_setpixel(xp, yp, color);
      }
    }
    
  }

  return error_code;
}



// // Adaptation of Bresenham's line drawing algorithm, (soon te be) optimised for c-code execution
// // This function specifically draws the horizontal lines
// int API_draw_line(int x_1, int y_1, int x_2, int y_2, int color, int weight, int reserved)
// {
//   int error_code = 0;

//   // Calculate x and y delta's
//   int dx = abs(x_2 - x_1);
//   int dy = abs(y_2 - y_1);
//   // Calculate the step needed for every octant, in each octant, either x or y is dominant, so we calculate
//   // sx (stepx) and sy (stepy) now for later use, when we have determined if the line is vertical or horizontal
//   int sx = (x_1 < x_2) ? 1 : -1;
//   int sy = (y_1 < y_2) ? 1 : -1;

//   // Remember the starting values for x and y
//   int x = x_1;
//   int y = y_1;

//   // If the x difference is bigger than the y difference, it means the line to be drawn is considered horizontal
//   if (dx >= dy)
//   {
//     // Calculate the first pixel change needed to draw the line
//     int p = 2 * dy - dx;

//     for(int i = 0; i <= dx; i++)
//     {
//       // Draw the current line coordinate to the framebuffer
//       API_internalcall_setpixel(x, y, color);

//       // If there is a change needed, P would be 0 or higher
//       if(p >= 0)
//       {
//         // Add sy to y, sy is either 1 or -1, depending in which octant the line has to be drawn
//         y += sy;
//         // Calculate the next value of p
//         p -= 2 * dx;
//       }
//       // Calculate the rest of the next value of p, this part always has to be calculated, no matter the value of p
//       p += 2 * dy;
//       // Increment x by either 1 or -1s
//       x += sx;
//     }



//   // If the x difference is not bigger than the y difference, it means the line to be drawn is considered vertical
//   } else {
//     // Calculate the first pixel change needed to draw the line
//     int p = 2 * dx - dy;

//     for(int i = 0; i <= dy; i++)
//     {
//       // Draw the current line coordinate to the framebuffer
//       API_internalcall_setpixel(x, y, color);

//       if(p >= 0)
//       {
//         // Add sx to x, it is either 1 or -1, depending on the octant to be drawn
//         x += sx;
//         // Calculate the value of p
//         p -= 2 * dy;
//       }
//       // Calculate the rest of the value of P, this part always has to be calculated, no matter the value of p
//       p += 2 * dx;
//       // Add either 1 or -1 to y, depends in which octant the line has to be drawn
//       y += sy;
//     }
//   }

//   return error_code;
// }



static int isqrt(int n)
{
  if (n <= 0) return 0;
  int res = 0;
  int bit = 1 << 30;

  while (bit > n)
    bit >>= 2;

  while (bit != 0)
  {
    if (n >= res + bit)
    {
      n -= res + bit;
      res = (res >> 1) + bit;
    }
    else
    {
      res >>= 1;
    }
    bit >>= 2;
  }
  return res;
}

// Jouw eigen 1-pixel Bresenham-functie als bouwsteen
static void draw_single_line(int start_x, int start_y, int dx, int dy, int sx, int sy, int color)
{
  int x = start_x;
  int y = start_y;

  if (dx >= dy)
  {
    int p = 2 * dy - dx;
    for (int i = 0; i <= dx; i++)
    {
      API_internalcall_setpixel(x, y, color);
      if (p >= 0)
      {
        y += sy;
        p -= 2 * dx;
      }
      p += 2 * dy;
      x += sx;
    }
  }
  else
  {
    int p = 2 * dx - dy;
    for (int i = 0; i <= dy; i++)
    {
      API_internalcall_setpixel(x, y, color);
      if (p >= 0)
      {
        x += sx;
        p -= 2 * dy;
      }
      p += 2 * dx;
      y += sy;
    }
  }
}

int API_draw_line(int x_1, int y_1, int x_2, int y_2, int color, int weight, int reserved)
{
  int error_code = 0;

  int dx = abs(x_2 - x_1);
  int dy = abs(y_2 - y_1);
  int sx = (x_1 < x_2) ? 1 : -1;
  int sy = (y_1 < y_2) ? 1 : -1;


  // Bereken hoeveel loodrechte stappen nodig zijn voor de gewenste lijndikte
  int ed = isqrt(dx * dx + dy * dy);
  if (ed == 0) ed = 1;
  int dominant = (dx >= dy) ? dx : dy;
  int steps = (weight * dominant + ed / 2) / ed;
  if (steps < 1) steps = 1;

  // Richting loodrecht (90 graden) op de lijn
  int pdx = dy;
  int pdy = dx;
  int psx = -sy;
  int psy = sx;

  int start_x = x_1;
  int start_y = y_1;
  int half = steps / 2;

  if (dx >= dy)
  {
    // Loodrechte lijn wordt gedomineerd door de y-as (pdy >= pdx)
    int perr = 2 * pdx - pdy;

    // 1. Stap eerst half terug zodat de lijn gecentreerd om (x_1, y_1) ligt
    for (int i = 0; i < half; i++)
    {
      start_y -= psy;
      if (perr >= 0)
      {
        start_x -= psx;
        perr -= 2 * pdy;
      }
      perr += 2 * pdx;
    }

    // 2. Teken alle parallelle lijnen over de loodrechte breedte
    perr = 2 * pdx - pdy;
    for (int i = 0; i < steps; i++)
    {
      draw_single_line(start_x, start_y, dx, dy, sx, sy, color);

      if (i == steps - 1) break;

      start_y += psy;
      if (perr >= 0)
      {
        // Anti-gat lijn bij een diagonale stap van de buitenste loop
        draw_single_line(start_x, start_y, dx, dy, sx, sy, color);
        start_x += psx;
        perr -= 2 * pdy;
      }
      perr += 2 * pdx;
    }
  }
  else
  {
    // Loodrechte lijn wordt gedomineerd door de x-as (pdx > pdy)
    int perr = 2 * pdy - pdx;

    // 1. Stap eerst half terug om te centreren
    for (int i = 0; i < half; i++)
    {
      start_x -= psx;
      if (perr >= 0)
      {
        start_y -= psy;
        perr -= 2 * pdx;
      }
      perr += 2 * pdy;
    }

    // 2. Teken alle parallelle lijnen over de loodrechte breedte
    perr = 2 * pdy - pdx;
    for (int i = 0; i < steps; i++)
    {
      draw_single_line(start_x, start_y, dx, dy, sx, sy, color);

      if (i == steps - 1) break;

      start_x += psx;
      if (perr >= 0)
      {
        // Anti-gat lijn bij een diagonale stap van de buitenste loop
        draw_single_line(start_x, start_y, dx, dy, sx, sy, color);
        start_y += psy;
        perr -= 2 * pdx;
      }
      perr += 2 * pdy;
    }
  }

  return error_code;
}