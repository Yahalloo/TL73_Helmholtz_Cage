/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32g4xx_hal.h"
#include "stm32g4xx_ll_adc.h"
#include "stm32g4xx_ll_dma.h"
#include "stm32g4xx_ll_i2c.h"
#include "stm32g4xx_ll_iwdg.h"
#include "stm32g4xx_ll_lpuart.h"
#include "stm32g4xx_ll_rcc.h"
#include "stm32g4xx_ll_bus.h"
#include "stm32g4xx_ll_crs.h"
#include "stm32g4xx_ll_system.h"
#include "stm32g4xx_ll_exti.h"
#include "stm32g4xx_ll_cortex.h"
#include "stm32g4xx_ll_utils.h"
#include "stm32g4xx_ll_pwr.h"
#include "stm32g4xx_ll_spi.h"
#include "stm32g4xx_ll_tim.h"
#include "stm32g4xx_ll_gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);
void MX_GPIO_Init(void);
void MX_DMA_Init(void);
void MX_LPUART1_UART_Init(void);
void MX_TIM1_Init(void);
void MX_I2C1_Init(void);
void MX_ADC1_Init(void);
void MX_ADC2_Init(void);
void MX_ADC3_Init(void);
void MX_SPI1_Init(void);
void MX_TIM8_Init(void);
void MX_IWDG_Init(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define B1_Pin LL_GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define Temp_SenseZ_Pin LL_GPIO_PIN_0
#define Temp_SenseZ_GPIO_Port GPIOC
#define Temp_SenseY_Pin LL_GPIO_PIN_1
#define Temp_SenseY_GPIO_Port GPIOC
#define MAG_DRDY_Pin LL_GPIO_PIN_2
#define MAG_DRDY_GPIO_Port GPIOC
#define IPROPI_X_Pin LL_GPIO_PIN_3
#define IPROPI_X_GPIO_Port GPIOC
#define ISENSE_CoilX_Pin LL_GPIO_PIN_0
#define ISENSE_CoilX_GPIO_Port GPIOA
#define Temp_SenseX_Pin LL_GPIO_PIN_1
#define Temp_SenseX_GPIO_Port GPIOA
#define LPUART1_TX_Pin LL_GPIO_PIN_2
#define LPUART1_TX_GPIO_Port GPIOA
#define LPUART1_RX_Pin LL_GPIO_PIN_3
#define LPUART1_RX_GPIO_Port GPIOA
#define ISENSE_CoilY_Pin LL_GPIO_PIN_4
#define ISENSE_CoilY_GPIO_Port GPIOA
#define SPI_SCLK_Pin LL_GPIO_PIN_5
#define SPI_SCLK_GPIO_Port GPIOA
#define SPI_SDO_Pin LL_GPIO_PIN_6
#define SPI_SDO_GPIO_Port GPIOA
#define SPI_SDI_Pin LL_GPIO_PIN_7
#define SPI_SDI_GPIO_Port GPIOA
#define IPROPI_Z_Pin LL_GPIO_PIN_4
#define IPROPI_Z_GPIO_Port GPIOC
#define Temp_DrvX_Pin LL_GPIO_PIN_5
#define Temp_DrvX_GPIO_Port GPIOC
#define ISENSE_CoilZ_Pin LL_GPIO_PIN_0
#define ISENSE_CoilZ_GPIO_Port GPIOB
#define Temp_DrvZ_Pin LL_GPIO_PIN_1
#define Temp_DrvZ_GPIO_Port GPIOB
#define IPROPI_Y_Pin LL_GPIO_PIN_2
#define IPROPI_Y_GPIO_Port GPIOB
#define FAULT_CoilZ_Pin LL_GPIO_PIN_10
#define FAULT_CoilZ_GPIO_Port GPIOB
#define FAULT_CoilX_Pin LL_GPIO_PIN_12
#define FAULT_CoilX_GPIO_Port GPIOB
#define Temp_DrvY_Pin LL_GPIO_PIN_13
#define Temp_DrvY_GPIO_Port GPIOB
#define FAULT_CoilY_Pin LL_GPIO_PIN_15
#define FAULT_CoilY_GPIO_Port GPIOB
#define PWM_A_CoilZ_Pin LL_GPIO_PIN_6
#define PWM_A_CoilZ_GPIO_Port GPIOC
#define PWM_B_CoilZ_Pin LL_GPIO_PIN_7
#define PWM_B_CoilZ_GPIO_Port GPIOC
#define LED_RUN_Pin LL_GPIO_PIN_8
#define LED_RUN_GPIO_Port GPIOC
#define LED_IDLE_Pin LL_GPIO_PIN_9
#define LED_IDLE_GPIO_Port GPIOC
#define PWM_B_CoilY_Pin LL_GPIO_PIN_8
#define PWM_B_CoilY_GPIO_Port GPIOA
#define PWM_A_CoilX_Pin LL_GPIO_PIN_9
#define PWM_A_CoilX_GPIO_Port GPIOA
#define PWM_A_CoilY_Pin LL_GPIO_PIN_10
#define PWM_A_CoilY_GPIO_Port GPIOA
#define PWM_B_CoilX_Pin LL_GPIO_PIN_11
#define PWM_B_CoilX_GPIO_Port GPIOA
#define BUZZER_Pin LL_GPIO_PIN_12
#define BUZZER_GPIO_Port GPIOA
#define T_SWDIO_Pin LL_GPIO_PIN_13
#define T_SWDIO_GPIO_Port GPIOA
#define T_SWCLK_Pin LL_GPIO_PIN_14
#define T_SWCLK_GPIO_Port GPIOA
#define MAG_SCL_Pin LL_GPIO_PIN_15
#define MAG_SCL_GPIO_Port GPIOA
#define DRV_EN_CoilX_Pin LL_GPIO_PIN_10
#define DRV_EN_CoilX_GPIO_Port GPIOC
#define DRV_EN_CoilY_Pin LL_GPIO_PIN_11
#define DRV_EN_CoilY_GPIO_Port GPIOC
#define DRV_EN_CoilZ_Pin LL_GPIO_PIN_12
#define DRV_EN_CoilZ_GPIO_Port GPIOC
#define MAG_CS_Pin LL_GPIO_PIN_2
#define MAG_CS_GPIO_Port GPIOD
#define RUN_SENSE_Pin LL_GPIO_PIN_5
#define RUN_SENSE_GPIO_Port GPIOB
#define FAN_EN_Pin LL_GPIO_PIN_6
#define FAN_EN_GPIO_Port GPIOB
#define MAG_SDA_Pin LL_GPIO_PIN_7
#define MAG_SDA_GPIO_Port GPIOB
#define LED_FAULT_Pin LL_GPIO_PIN_9
#define LED_FAULT_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
