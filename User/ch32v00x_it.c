/********************************** (C) COPYRIGHT *******************************
 * File Name          : ch32v00x_it.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2023/12/25
 * Description        : Main Interrupt Service Routines.
*********************************************************************************
* Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/
#include <ch32v00x_it.h>

void NMI_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void HardFault_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void EXTI7_0_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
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

void EXTI7_0_IRQHandler(void)
{
  if ((EXTI->INTFR & EXTI_Line6) != RESET)
  {
    EXTI->INTFR = EXTI_Line6;
    if ((GPIOD->INDR & GPIO_Pin_6) != RESET)
    {
      // code for GPIO high
#ifdef BOB
      GPIOD->BSHR = GPIO_Pin_4;
      __NOP();
      GPIOD->BCR = GPIO_Pin_4;
#endif
    }
    else
    {
      // code for GPIO low
#ifdef BOB
      GPIOD->BSHR = GPIO_Pin_5;
      __NOP();
      GPIOD->BCR = GPIO_Pin_5;
#endif
      TIM1->SMCFGR &= (u16)~(0x2); // set slave mode to reset
      TIM1->CTLR1 &= (u16)~TIM_OPM; // set to repetitive mode
      TIM1->CTLR1 |= TIM_CEN; // one pulse mode
    }
  }
}

void TIM1_UP_IRQHandler(void)
{
  TIM1->INTFR = (u16)~TIM_IT_Update;
#ifdef BOB
  GPIOC->BSHR = GPIO_Pin_0;
  __NOP();
  GPIOC->BCR = GPIO_Pin_0;
#endif
  if ((GPIOD->INDR & GPIO_Pin_6) != RESET)
  {
    TIM1->CTLR1 &= (u16)~TIM_CEN; // disable timer
    TIM1->SMCFGR |= TIM_SlaveMode_Trigger; // set slave mode to trigger
    TIM1->CTLR1 |= TIM_OPM; // one pulse mode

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

    TIM1->CH4CVR = (u16)gBAUD_CC[gBAUD_Num];
    TIM1->INTFR = (u16)~TIM_IT_CC4; // don't touch this, we need this
  }
}

void TIM1_CC_IRQHandler(void)
{
  if ((TIM1->INTFR & TIM_IT_CC1) != RESET)
  {
    TIM1->INTFR = (u16)~TIM_IT_CC1;
#ifdef BOB
    GPIOC->BSHR = GPIO_Pin_6;
    __NOP();
    GPIOC->BCR = GPIO_Pin_6;
#endif
    if (gCC_I < C_LEN_CC)
      gCC[gCC_I++] = TIM1->CH1CVR;
  }
  if ((TIM1->INTFR & TIM_IT_CC2) != RESET)
  {
    TIM1->INTFR = (u16)~TIM_IT_CC2;
    u16 ch2 = TIM1->CH2CVR;
    u16 ch1 = TIM1->CH1CVR;
#ifdef BOB
    GPIOC->BSHR = GPIO_Pin_6;
    __NOP();
    GPIOC->BCR = GPIO_Pin_6;
#endif
    if (ch2 < 1000 && ch2 > ch1)
    {
      if (gCC_I < C_LEN_CC)
        gCC[gCC_I++] = ch2 - ch1 + 1;
    }
  }
  if ((TIM1->INTFR & TIM_IT_CC4) != RESET)
  {
    TIM1->INTFR = (u16)~TIM_IT_CC4;
    TIM1->CH4CVR = (u16)0; // set the pwm output low
  }
}
