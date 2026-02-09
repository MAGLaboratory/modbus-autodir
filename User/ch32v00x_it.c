/********************************* (C) COPYRIGHT *******************************
 * File Name          : ch32v00x_it.c
 * Author             : B. Kirisaki (MAG Laboratory)
 * Version            : V1.0.0
 * Date               : 2026/01/20
 * Description        : Main Interrupt Service Routines.
 *******************************************************************************
 * Copyright (c) 2026 Makers, Artists, and Gadgeteers Laboratory, Inc.
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 ******************************************************************************/
#include <ch32v00x_it.h>

void NMI_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void HardFault_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void TIM1_UP_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void TIM1_CC_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));

/*********************************************************************
 * @fn      NMI_Handler
 *
 * @brief   This function handles NMI exception.
 *
 * @return  none
 */
void NMI_Handler(void)
{
  while (1)
  {
  }
}

/*********************************************************************
 * @fn      HardFault_Handler
 *
 * @brief   This function handles Hard Fault exception.
 *
 * @return  none
 */
void HardFault_Handler(void)
{
  NVIC_SystemReset();
  while (1)
  {
  }
}

/*********************************************************************
 * @fn      TIM1_UP_IRQHandler
 *
 * @brief   handles timer updates; most of the functionality happens during
 * timer updates involving a bus idle state where the next baud rate is
 * calculated
 *
 * @return  none
 */
void TIM1_UP_IRQHandler(void)
{
#ifdef BOB
  GPIOC->BSHR = GPIO_Pin_0;
#endif
  TIM1->INTFR = (u16)~TIM_IT_Update; // clear timer flag
  // the UART line is high
  if ((GPIOD->INDR & GPIO_Pin_6) != RESET)
  {
    TIM1->SMCFGR |= TIM_SlaveMode_Trigger; // set slave mode to trigger
    TIM1->CTLR1 |= TIM_OPM; // one pulse mode
    TIM1->CTLR1 &= (u16)~TIM_CEN; // disable timer

    // find baud rate
    if (gCC_I > 0)
    {
      // minimum counts for bit transitions
      u16 min_cnt = gCC[0];
      for (u8 i = 1; i < gCC_I; i++)
      {
        if (gCC[i] < min_cnt)
          min_cnt = gCC[i];
      }
      gCC_I = 0;

      // look through baud rates
      for (gBAUD_Num = 0; gBAUD_Num < C_NUM_BAUD - 1; gBAUD_Num++)
      {
        if (min_cnt <= gBAUD_Per[gBAUD_Num])
          break;
      }
      gBAUD_Num = 7 - gBAUD_Num;
    }

    // set timer baud rate from found baud rate
    TIM1->CH4CVR = (u16)gBAUD_OC[gBAUD_Num];
    TIM1->INTFR = (u16)~TIM_IT_CC4; // don't touch this, we need this
    // the timer compare flag 4 needs to be reset because it becomes set
    // during the execution of the `TIM1_CC_IRQHandler` after we set OC4 to 0
    // set timer period from the found baud rate
    TIM1->ATRLR = (u16)(gBAUD_OC[gBAUD_Num] + 1U);
  }
#ifdef BOB
  GPIOC->BCR = GPIO_Pin_0;
#endif
}

/*********************************************************************
 * @fn      TIM1_CC_IRQHandler
 *
 * @brief   handles timer comparisons; bit period data is recorded in this
 * interrupt and some timer configuration for repetitive mode
 *
 * @return  none
 */
void TIM1_CC_IRQHandler(void)
{
#ifdef BOB
    GPIOC->BSHR = GPIO_Pin_6;
#endif
  // cc1 (rising edge)
  if ((TIM1->INTFR & TIM_IT_CC1) != RESET)
  {
    TIM1->INTFR = (u16)~TIM_IT_CC1; // clear interrupt flag
    // bit period recording
    if (gCC_I < C_LEN_CC)
    {
      // plus one compensation determined from testing
      // likely because of a race condition between the counter and the edge
      gCC[gCC_I++] = TIM1->CH1CVR + 1;
    }
  }
  // cc2 (falling edge)
  if ((TIM1->INTFR & TIM_IT_CC2) != RESET)
  {
    TIM1->INTFR = (u16)~TIM_IT_CC2; // clear interrupt flag
    // bit period recording
    u16 ch2 = TIM1->CH2CVR;
    u16 ch1 = TIM1->CH1CVR;
    if (ch2 < 1000 && ch2 > ch1)
    {
      if (gCC_I < C_LEN_CC)
        gCC[gCC_I++] = ch2 - ch1;
    }
    // timer setting change
    TIM1->SMCFGR &= (u16)~(0x2); // set slave mode to reset
    TIM1->CTLR1 &= (u16)~TIM_OPM; // set to repetitive mode
    TIM1->CTLR1 |= TIM_CEN; // run the timer continuously
  }
  // cc4 (direction output low)
  if ((TIM1->INTFR & TIM_IT_CC4) != RESET)
  {
    TIM1->INTFR = (u16)~TIM_IT_CC4;
    TIM1->CH4CVR = (u16)0; // set the pwm output low
  }
#ifdef BOB
  GPIOC->BCR = GPIO_Pin_6;
#endif
}
