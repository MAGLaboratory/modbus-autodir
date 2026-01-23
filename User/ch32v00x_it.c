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
  if (EXTI_GetITStatus(EXTI_Line6)!=RESET)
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
      GPIOD->BSHR = GPIO_Pin_0;
      TIM_SelectSlaveMode(TIM1, TIM_SlaveMode_Reset);
      TIM_SelectOnePulseMode(TIM1, TIM_OPMode_Repetitive);
      TIM_Cmd(TIM1, ENABLE);
      TIM_GenerateEvent(TIM1, TIM_EventSource_Update);
    }
  }
}

void TIM1_UP_IRQHandler(void)
{
  TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
#ifdef BOB
  GPIOC->BSHR = GPIO_Pin_0;
  __NOP();
  GPIOC->BCR = GPIO_Pin_0;
#endif
  if ((GPIOD->INDR & GPIO_Pin_6) != RESET)
  {
    GPIOD->BCR = GPIO_Pin_0;
    TIM_Cmd(TIM1, DISABLE);
    TIM1->CH4CVR = (u16)360;
    TIM_ClearITPendingBit(TIM1, TIM_IT_CC4); // don't touch this
    TIM_SelectSlaveMode(TIM1, TIM_SlaveMode_Trigger);
    TIM_SelectOnePulseMode(TIM1, TIM_OPMode_Single);
  }
}

void TIM1_CC_IRQHandler(void)
{
  if (TIM_GetITStatus(TIM1, TIM_IT_CC1) != RESET)
  {
    TIM_ClearITPendingBit(TIM1, TIM_IT_CC1);
#ifdef BOB
    GPIOC->BSHR = GPIO_Pin_6;
    __NOP();
    GPIOC->BCR = GPIO_Pin_6;
#endif
    if (gCC_I >= C_LEN_CC)
      gCC_I = 0;

    gCC[gCC_I++] = TIM1->CH1CVR;
  }
  if (TIM_GetITStatus(TIM1, TIM_IT_CC2) != RESET)
  {
    TIM_ClearITPendingBit(TIM1, TIM_IT_CC2);
    u16 ch2 = TIM1->CH2CVR;
    u16 ch1 = TIM1->CH1CVR;
#ifdef BOB
    GPIOC->BSHR = GPIO_Pin_6;
    __NOP();
    GPIOC->BCR = GPIO_Pin_6;
#endif
    if (ch2 < 1000 && ch2 > ch1)
    {
      if (gCC_I >= C_LEN_CC)
        gCC_I = 0;

      gCC[gCC_I++] = ch2 - ch1 + 1;
    }
  }
  if (TIM_GetITStatus(TIM1, TIM_IT_CC4) != RESET)
  {
    TIM_ClearITPendingBit(TIM1, TIM_IT_CC4);
    TIM1->CH4CVR = (u16)0;
  }
}
