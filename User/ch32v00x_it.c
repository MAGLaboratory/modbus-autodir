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
  if ((GPIOD->INDR & GPIO_Pin_6) != 0)
    GPIOD->BCR = GPIO_Pin_0;
}

void TIM1_CC_IRQHandler(void)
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
