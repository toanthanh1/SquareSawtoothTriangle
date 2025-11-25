/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/


#include "stm32f4xx.h"


// Initialize Timer4 in Output Compare mode for waveform generation
// PD12 (Green): Square wave
// PD13 (Orange): Sawtooth wave
// PD14 (Red): Triangle wave
void TIM4_OC_Init(void) {
  // Enable clock for TIM4 and GPIOD
  RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;

  // Configure PD12, PD13, PD14 as Alternate Function (AF2 for TIM4)
  GPIOD->MODER &= ~((3 << (12*2)) | (3 << (13*2)) | (3 << (14*2)));
  GPIOD->MODER |=  ((2 << (12*2)) | (2 << (13*2)) | (2 << (14*2)));
  GPIOD->AFR[1] &= ~((0xF << ((12-8)*4)) | (0xF << ((13-8)*4)) | (0xF << ((14-8)*4)));
  GPIOD->AFR[1] |=  ((2 << ((12-8)*4)) | (2 << ((13-8)*4)) | (2 << ((14-8)*4)));

  // Set timer parameters: PSC, ARR for desired period (example: 100Hz)
  TIM4->PSC = 8399; // Prescaler (84MHz/8400 = 10kHz)
  TIM4->ARR = 99;   // Auto-reload (10kHz/100 = 100Hz, period 10ms)

  // Configure Output Compare for 3 channels (PWM mode 1)
  TIM4->CCMR1 = (6 << 4) | (6 << 12); // OC1, OC2: PWM mode 1 (bits 6:4, 14:12)
  TIM4->CCMR2 = (6 << 4);             // OC3: PWM mode 1 (bits 6:4)
  TIM4->CCER  = (1 << 0) | (1 << 4) | (1 << 8); // Enable OC1, OC2, OC3 output

  // Initial compare values
  TIM4->CCR1 = 0; // PD12 (Green) - Square
  TIM4->CCR2 = 0; // PD13 (Orange) - Sawtooth
  TIM4->CCR3 = 0; // PD14 (Red) - Triangle

  // Enable counter
  TIM4->CR1 |= TIM_CR1_CEN;
}






int main(void)
{
  TIM4_OC_Init();

  uint32_t cnt = 0;
  uint32_t period = 200; // 200 timer ticks = 1 waveform period (10ms x 200 = 2s)

  while (1)
  {
    // Square wave for PD12 (Green): 50% duty cycle
    if ((cnt % period) < (period/2))
      TIM4->CCR1 = TIM4->ARR; // HIGH
    else
      TIM4->CCR1 = 0;         // LOW

    // Sawtooth wave for PD13 (Orange)
    TIM4->CCR2 = (cnt % period) * (TIM4->ARR) / period;

    // Triangle wave for PD14 (Red)
    uint32_t tri = cnt % period;
    if (tri < period/2)
      TIM4->CCR3 = tri * (TIM4->ARR) / (period/2);
    else
      TIM4->CCR3 = (period - tri) * (TIM4->ARR) / (period/2);

    cnt = (cnt + 1) % period;

    // Delay ~10ms (adjust for your MCU speed if needed)
    for (volatile uint32_t i = 0; i < 50000; ++i);
  }
}


// SystemClock_Config is not needed for bare metal (HSI default)







/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */

// Error_Handler is not needed for bare metal

