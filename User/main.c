/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : Brandon
 * Version            : V1.0.0
 * Date               : 2026/01/20
 * Description        : Main program body.
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/*
 *@Note
 * TODO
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

 u8 gBAUD_Num = 5;

// the following period calculations are reversed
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

const u16 gBAUD_CC[C_NUM_BAUD] =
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
    
    // Pin 1 is used for USART and timer input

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
    GPIO_InitSr.GPIO_Speed = GPIO_Speed_10MHz;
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

void APP_INTC_INIT(void)
{
    EXTI_InitTypeDef EXTI_InitSr = {0};
    NVIC_InitTypeDef NVIC_InitSr = {0};

    GPIO_EXTILineConfig(GPIO_PortSourceGPIOD, GPIO_PinSource6);
    EXTI_InitSr.EXTI_Line = EXTI_Line6;
    EXTI_InitSr.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitSr.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
    EXTI_InitSr.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitSr);

    NVIC_InitSr.NVIC_IRQChannel = EXTI7_0_IRQn;
    NVIC_InitSr.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitSr.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitSr.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitSr);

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
    TIM_TBInitSr.TIM_Period = 5769;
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

// no usart init yet at this point in the project
void USARTx_CFG(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure = {0};
    USART_InitTypeDef USART_InitStructure = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_USART1, ENABLE);

    /* USART1 TX-->D.5   RX-->D.6 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

    USART_Init(USART1, &USART_InitStructure);
    USART_Cmd(USART1, ENABLE);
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
    APP_INTC_INIT();
    APP_TIM_INIT();

    while(1)
    {
        // spin
    }
}
