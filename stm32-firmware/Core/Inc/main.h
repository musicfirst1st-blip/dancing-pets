/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  */

#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Exported types ------------------------------------------------------------*/

/* Exported constants --------------------------------------------------------*/

/* LED Configuration */
#define LED_PIN                     GPIO_PIN_12
#define LED_GPIO_PORT               GPIOD
#define LED_GPIO_CLK_ENABLE()       __HAL_RCC_GPIOD_CLK_ENABLE()

/* Timer Configuration */
#define TIMER_PRESCALER             (84-1)      // For 1MHz timer clock (84MHz / 84)
#define TIMER_PERIOD                (200000-1)  // 200ms at 1MHz = 200,000 counts

/* Exported macro ------------------------------------------------------------*/

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
