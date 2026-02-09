/********************************* (C) COPYRIGHT *******************************
 * File Name          : ch32v00x_conf.h
 * Author             : B. Kirisaki (MAG Laboratory)
 * Version            : V1.0.0
 * Date               : 2026/01/20
 * Description        : Library configuration file.
 *******************************************************************************
 * Copyright (c) 2026 Makers, Artists, and Gadgeteers Laboratory, Inc.
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 ******************************************************************************/
#ifndef __CH32V00x_CONF_H
#define __CH32V00x_CONF_H

#include <ch32v00x_adc.h>
#include <ch32v00x_dbgmcu.h>
#include <ch32v00x_dma.h>
#include <ch32v00x_exti.h>
#include <ch32v00x_flash.h>
#include <ch32v00x_gpio.h>
#include <ch32v00x_i2c.h>
#include <ch32v00x_it.h>
#include <ch32v00x_iwdg.h>
#include <ch32v00x_misc.h>
#include <ch32v00x_pwr.h>
#include <ch32v00x_rcc.h>
#include <ch32v00x_spi.h>
#include <ch32v00x_tim.h>
#include <ch32v00x_usart.h>
#include <ch32v00x_wwdg.h>
#include <ch32v00x_opa.h>

/* Project defines */
#define BOB (1)
//#define SOP8 (1)
#define C_LEN_CC (32)
#define C_NUM_BAUD (8)

/* Global Variables */
extern vu8 gCC_I;
extern vu16 gCC[C_LEN_CC];

extern u8 gBAUD_Num;
extern const u16 gBAUD_Per[C_NUM_BAUD];
extern const u16 gBAUD_OC[C_NUM_BAUD];

#endif /* __CH32V00x_CONF_H */


	
	
	
