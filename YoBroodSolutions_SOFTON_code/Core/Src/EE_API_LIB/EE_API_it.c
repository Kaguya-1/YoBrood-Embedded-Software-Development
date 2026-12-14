#include "EE_API.h"
#include "main.h"
#include "stm32f4xx_hal_dma.h"
#include "stm32f4xx_it.h"
#include "SYSTEM_drivers.h"


volatile uint32_t dbg_t_enable = 0;

uint8_t VGA_BlackLine[VGA_DISPLAY_X + 1] = {0};
int VGA_LineCounter;
// This bool is used to track activity of the video frame
// This can then be used to only make changes to the framebuffer while this bool is false
bool VGA_VideoFrameActive;

/**
  * @brief This function handles TIM2 global interrupt.
  */
void TIM2_IRQHandler(void)
{
  /* USER CODE BEGIN TIM2_IRQn 0 */

  /* USER CODE END TIM2_IRQn 0 */
  //HAL_TIM_IRQHandler(&htim2);
  /* USER CODE BEGIN TIM2_IRQn 1 */
  __HAL_TIM_CLEAR_IT(&htim2, TIM_IT_CC3); // uncomment HAL_TIM_IRQHandler(&htim2); ^^
  
  /* USER CODE END TIM2_IRQn 1 */
}


/**
  * @brief This function handles DMA2 stream5 global interrupt.
  */
void DMA2_Stream5_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_tim1_up);
}


uint32_t VGA_framebufferLine_select(int line)
{
  if((VGA.hsync_cnt >= VGA_VSYNC_BILD_START) && (VGA.hsync_cnt <= VGA_VSYNC_BILD_STOP))
  {
    // Video frame is active, set the bool tracking this to zero
    VGA_VideoFrameActive = 1;
    // Line doubling, 37-36 / 2 = 0,5 -> averages out to 1, 38-36 / 2 = 1, so still one
    // This doubles the lines, which is needed with the current resolution of 320x240
    uint32_t VGA_SelectedRow = (line - VGA_VSYNC_BILD_START) / 2U;
    return (uint32_t)&VGA_RAM1[VGA_SelectedRow * (VGA_DISPLAY_X + 1U)];
  } else {
    // Video frame is not active, set the bool tracking this to zero
    VGA_VideoFrameActive = 0;
    // Return a black line when we have reached the end of the video frame
    return (uint32_t)VGA_BlackLine;
  }
}


void VGA_framebufferLine_arm(int line)
{
  // Disable dma requests for timer 1
  TIM1->DIER &= ~TIM_DIER_UDE;
  // Write 0 to control register for timer 1, disabling timer 1 in the process
  TIM1->CR1 &= ~TIM_CR1_CEN;
  // Set the count of timer 1 to 0
  TIM1->CNT = 0;
  // Reset status flags for timer 1
  TIM1->SR = 0;

  // Start the DMA in interrupt mode
  if(HAL_DMA_Start_IT(&hdma_tim1_up, VGA_framebufferLine_select(line), VGA_GPIOE_ODR_ADDRESS, VGA_DISPLAY_X + 1U) != HAL_OK)
  {
    SYSTEM_error_handler();
    return;
  }

  // Enable the DMA update request for timer 1
  __HAL_TIM_ENABLE_DMA(&htim1, TIM_DMA_UPDATE);
  // Write 1 to control register for timer 1, it is now waiting for the next trigger from TIM2
  TIM1->CR1 |= TIM_CR1_CEN;
}



/**
 * @brief Handles initialization of the next DMA transfer and toggles the HSYNC pin
 * @param hdma pointer to the dma that executed this function
 */
void VGA_framebufferLine_complete(DMA_HandleTypeDef *hdma)
{
  // Check if the callback really was from a tim1_up request for the dma
  if(hdma != &hdma_tim1_up)
  {
    return;
  }

  // Up the linecounter with 1
  VGA_LineCounter++;

  // Check whether we have reached the end of the frame
  if (VGA_LineCounter >= VGA_VSYNC_PERIODE)
  {
    VGA_LineCounter = 0;
  }

  // Write linecounter to the hsync counter
  VGA.hsync_cnt = VGA_LineCounter;

  // Disables and enables the hsync pin based on the hsync_cnt in the VGA struct
  GPIOB->BSRR = (VGA.hsync_cnt < VGA_VSYNC_IMP) ? VGA_VSYNC_Pin << 16u: VGA_VSYNC_Pin;

  // Arm the next framebuffer line
  VGA_framebufferLine_arm(VGA_LineCounter);
}