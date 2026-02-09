/********************************** (C) COPYRIGHT *****************************
 * File Name          : main.c
 * Author             : B. Kirisaki
 * Version            : V1.0.0
 * Date               : 2026/01/20
 * Description        : Main program body.
 ******************************************************************************
 * Copyright (c) 2026 Makers, Artists, and Gadgeteers Laboratory, Inc.
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *****************************************************************************/

/*
 *@Note
 * This automatic direction finder operates on modbus / RS485 lines and
 * automatically sets the "direction" signal on an RS485 transciever IC.
 * 
 * The direction output is now completed with the `T1CH4` output compare set
 * to PWM mode. `T1CH2` is configured for falling edge detection.  The timer is
 * initially `triggered` in `single pulse` mode.  The timer is later set to
 * `reset` on the same `T1CH2` and repeat continuously.
 *
 * While the output and timebase are configured, the timer's `T1CH2` (falling)
 * and `T1CH1` (rising) edges are recorded and kept in `gCC` for BAUD rate
 * calculation.  The midpoints between baud rates based on the current CC rate
 * are recorded and the rate immediately lower than that midpoint is selected as
 * the current rate.
 */

#include "debug.h"

/* Global define */

/* Global Variable */
vu8 gCC_I;
vu16 gCC[C_LEN_CC];

/*
 * Baud rates
 *
 * 0:   1200
 * 1:   2400
 * 2:   4800
 * 3:   9600
 * 4:  19200
 * 5:  38400
 * 6:  76800
 * 7: 115200
 */

 u8 gBAUD_Num = 5; // the default rate that this site uses is 38400

// the following period calculations are reversed from the previous baud
// enumerations
const u16 gBAUD_Per[C_NUM_BAUD] = 
{
    5,
    9,
    18,
    36,
    72,
    144,
    288,
    0
};

// the following is for the output comparison `T1CH4`
const u16 gBAUD_OC[C_NUM_BAUD] =
{
    5769,
    2884,
    1442,
    721,
    360,
    346,
    346,
    346
};

void APP_GPIO_INIT(void)
{
    GPIO_InitTypeDef GPIO_InitSr = {0};
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO | RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD, ENABLE);

#ifdef SOP8
    // Pin 1 (PD6) is used for USART and GPIO
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitSr);

    // (PA1) is used for timer input
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitSr);

    // Pin 2 is VSS

    // Pin 4 is VDD

    // Pins 3, 5, 6 are unused

    // Pin 7 (PC4) is TIM1CH4 output (DIR)
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_4;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_InitSr);

    // Pin 8 is used for programming

#endif
#ifdef BOB
    // Pin 1 (PD4) is used for high debug output
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_4;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitSr);

    // Pin 2 (PD5) is used for low debug output
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitSr);

    // Pin 3 (PD6) is used for USART and EXTI
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitSr);

    // Pin 5 (PA1) is used for timer input
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_1;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitSr);

    // Pin 6 (PA2) is used for output
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitSr);

    // Pin 8 (PD0) is used for main output
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitSr);

    // Pin 10 (PC0) is used for debug output
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitSr);

	// Pin 16 (PC6) is used for debug output
	GPIO_InitSr.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitSr.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitSr);
	
    // Pin 17 (PC7) is used for timer input (T1CH2) because PA1 is taken
    // on the BOB
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_7;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitSr);

    GPIO_PinRemapConfig(GPIO_PartialRemap1_TIM1, ENABLE);

    // Pin 20 (PD3) is used for t1ch4 output 
    GPIO_InitSr.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitSr.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitSr);

#endif

    return;
}

void APP_TIM_INIT(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
    NVIC_InitTypeDef NVIC_InitSr = {0};
    TIM_ICInitTypeDef TIM_ICInitSr = {0};
    TIM_OCInitTypeDef TIM_OCInitSr = {0};
    TIM_TimeBaseInitTypeDef TIM_TBInitSr = {0};

    /* 24 MHz must drive 750 us */
    TIM_TBInitSr.TIM_Period = (u16)(gBAUD_OC[0] + 1U);
    TIM_TBInitSr.TIM_Prescaler = 51;
    TIM_TBInitSr.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TBInitSr.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM1, &TIM_TBInitSr);

	TIM_ICStructInit(&TIM_ICInitSr);
	TIM_ICInitSr.TIM_Channel = TIM_Channel_1;
	TIM_ICInitSr.TIM_ICPrescaler = TIM_ICPSC_DIV1;
	TIM_ICInitSr.TIM_ICFilter = 0;
	TIM_ICInitSr.TIM_ICPolarity = TIM_ICPolarity_Rising;
	TIM_ICInitSr.TIM_ICSelection = TIM_ICSelection_IndirectTI;
	TIM_ICInit(TIM1, &TIM_ICInitSr);
	TIM_ITConfig(TIM1, TIM_IT_CC1, ENABLE);

    TIM_ICStructInit(&TIM_ICInitSr);
    TIM_ICInitSr.TIM_Channel = TIM_Channel_2;
    TIM_ICInitSr.TIM_ICPrescaler = TIM_ICPSC_DIV1;
    TIM_ICInitSr.TIM_ICFilter = 0;
    TIM_ICInitSr.TIM_ICPolarity = TIM_ICPolarity_Falling;
    TIM_ICInitSr.TIM_ICSelection = TIM_ICSelection_DirectTI;
    TIM_ICInit(TIM1, &TIM_ICInitSr);
    TIM_ITConfig(TIM1, TIM_IT_CC2, ENABLE);

    TIM_OCStructInit(&TIM_OCInitSr);
    TIM_OCInitSr.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitSr.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitSr.TIM_OutputNState = TIM_OutputNState_Disable;
    TIM_OCInitSr.TIM_Pulse = 360;
    TIM_OCInitSr.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitSr.TIM_OCNPolarity = TIM_OCNPolarity_High;
    TIM_OCInitSr.TIM_OCIdleState = TIM_OCIdleState_Reset;
    TIM_OCInitSr.TIM_OCNIdleState = TIM_OCNIdleState_Reset;
    TIM_OC4Init(TIM1, &TIM_OCInitSr);
    TIM_ITConfig(TIM1, TIM_IT_CC4, ENABLE);

    TIM_CtrlPWMOutputs(TIM1, ENABLE);

	NVIC_InitSr.NVIC_IRQChannel = TIM1_CC_IRQn;
	NVIC_InitSr.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitSr.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitSr.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitSr);

    TIM_SelectInputTrigger(TIM1, TIM_TS_TI2FP2);
    TIM_SelectSlaveMode(TIM1, TIM_SlaveMode_Trigger);
    TIM_SelectOnePulseMode(TIM1, TIM_OPMode_Single);
    TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);

    NVIC_InitSr.NVIC_IRQChannel = TIM1_UP_IRQn;
    NVIC_InitSr.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitSr.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitSr.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&NVIC_InitSr);
    return;
}

/*********************************************************************
 * @fn      main
 *
 * @brief   Main program.
 *
 * @return  none
 */
int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();
    APP_GPIO_INIT();
    APP_TIM_INIT();

    while(1)
    {
        // spin.  all of the functionality is done in interrupts.
    }
}
