/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body - LED Toggle using Timer Interrupt
  * @description    : This program toggles an LED every 200ms using TIM2 interrupt
  *                   without affecting the main loop operation.
  ******************************************************************************
  */

#include "main.h"
#include "stm32f4xx_it.h"

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim2;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM2_Init();

  /* Start Timer2 with interrupt */
  HAL_TIM_Base_Start_IT(&htim2);

  /* Infinite loop */
  /* 메인 루프는 타이머 인터럽트에 영향을 받지 않고 다른 작업 수행 가능 */
  while (1)
  {
    /* 메인 루프에서 다른 작업을 수행할 수 있습니다 */
    /* LED는 타이머 인터럽트에서 자동으로 토글됩니다 */

    /* 예: 다른 센서 읽기, 통신 처리 등 */
  }
}

/**
  * @brief System Clock Configuration
  * @retval None
  * @note  Configures the system clock to 168 MHz using HSE (8MHz)
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /* Configure the main internal regulator output voltage */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /* Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;    // 8MHz / 8 = 1MHz
  RCC_OscInitStruct.PLL.PLLN = 336;  // 1MHz * 336 = 336MHz
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2; // 336MHz / 2 = 168MHz
  RCC_OscInitStruct.PLL.PLLQ = 7;    // For USB OTG FS
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /* Initializes the CPU, AHB and APB buses clocks */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;   // 168MHz
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;    // 42MHz (TIM2 clock = 84MHz)
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;    // 84MHz

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  * @note  Initializes LED pin (PD12 on STM32F407 Discovery board)
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  LED_GPIO_CLK_ENABLE();

  /* Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_PORT, LED_PIN, GPIO_PIN_RESET);

  /* Configure GPIO pin : LED_PIN */
  GPIO_InitStruct.Pin = LED_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_GPIO_PORT, &GPIO_InitStruct);
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  * @note  Configures TIM2 to generate interrupt every 200ms
  *        - TIM2 Clock = 84MHz (APB1 * 2)
  *        - Prescaler = 84-1 -> Timer clock = 1MHz
  *        - Period = 200000-1 -> Interrupt every 200ms
  */
static void MX_TIM2_Init(void)
{
  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* TIM2 clock enable */
  __HAL_RCC_TIM2_CLK_ENABLE();

  /* TIM2 interrupt Init */
  HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(TIM2_IRQn);

  /* Configure TIM2 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = TIMER_PRESCALER;     // 84-1: 84MHz/84 = 1MHz
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = TIMER_PERIOD;           // 200000-1: 1MHz/200000 = 5Hz (200ms)
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }

  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }

  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called when TIM2 interrupt occurs
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* 200ms마다 호출되는 콜백 함수 */
  if (htim->Instance == TIM2)
  {
    /* LED 토글 - 메인 루프와 독립적으로 실행됨 */
    HAL_GPIO_TogglePin(LED_GPIO_PORT, LED_PIN);
  }
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
    /* LED를 빠르게 깜빡여서 에러 표시 */
    HAL_GPIO_TogglePin(LED_GPIO_PORT, LED_PIN);
    for(volatile uint32_t i = 0; i < 100000; i++);
  }
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
}
#endif /* USE_FULL_ASSERT */
