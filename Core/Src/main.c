/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "eth.h"
#include "tim.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"
#include "Bsp.h"
<<<<<<< HEAD
#include "Sampler.h"
#include "LedPwm.h"
#include "SerialCmd.h"
#include "Button.h"
=======
#include "LevelSensor.h"
>>>>>>> 2985d60bbe9537711bdbd0ed6291a5cbd366c7ea
#include <stdio.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ETH_Init();
<<<<<<< HEAD
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  MX_ADC1_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM6_Init();
  MX_TIM7_Init();
  MX_TIM12_Init();
  /* USER CODE BEGIN 2 */
  Bsp_Init();
  Sampler_Init();
  LedPwm_Init();
  SerialCmd_Init();
  Button_Init();
=======
  MX_TIM6_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  MX_ADC1_Init();

  /* USER CODE BEGIN 2 */
  Bsp_Init();
  LevelSensor_Init();
  Bsp_StartTimerInterrupt();

  printf("Sistema Inicializado. Lendo nivel do tanque...\r\n");
>>>>>>> 2985d60bbe9537711bdbd0ed6291a5cbd366c7ea
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
<<<<<<< HEAD
	  // Variáveis de controle estáticas
	  	  static uint16_t timer_1s_cnt = 0;
	  	  static uint8_t last_percent = 0;
	  	  static uint8_t is_debouncing = 0;

	  	  // 1. Tratamento do timer de 5ms e Impressão
	  	  if (Bsp_GetAdcTriggerFlag()) {
	  		  Bsp_ClearAdcTriggerFlag();

	  		  timer_1s_cnt++;
	  		  if (timer_1s_cnt >= 200) { // 200 amostras x 5ms = 1s
	  			  timer_1s_cnt = 0;
	  			  char msg[150];
	  			  sprintf(msg, "VALUE: %d%% || LED1: %d%% aceso || LED2: %d%% aceso || LED3: %d%% aceso || STATE: %s\r\n",
	  					  last_percent,
	  					  LedPwm_GetDuty(1), LedPwm_GetDuty(2), LedPwm_GetDuty(3),
	  					  Button_IsActive() ? "ON" : "OFF");
	  			  Bsp_Print(msg);
	  		  }

	  		  // Se ativo, lê ADC por polling e atualiza filtro e LEDs
	  		  if (Button_IsActive()) {
	  			  uint16_t adc_val = Bsp_ReadAdcPolling();
	  			  if (Sampler_ProcessSample(adc_val, &last_percent)) {
	  				  LedPwm_UpdateSelected(last_percent);
	  			  }
	  		  }
	  	  }

	  	  // 2. Tratamento da interrupção do botão (EXTI)
	  	  if (Bsp_GetExtiFlag()) {
	  		  Bsp_ClearExtiFlag();

	  		  // Só atende ao clique se não estiver no meio do tempo de proteção (debounce)
	  		  if (is_debouncing == 0) {
	  			  Button_Toggle();          // Muda o estado (Congela/Descongela) instantaneamente!
	  			  is_debouncing = 1;        // Ativa a flag de proteção contra ruído
	  			  Bsp_StartDebounceTimer(); // Inicia o timer de debounce (TIM7)
	  		  }
	  	  }

	  	  // 3. Tratamento do timer de Debounce (TIM7)
	  	  if (Bsp_GetDebounceFlag()) {
	  		  Bsp_ClearDebounceFlag();
	  		  Bsp_StopDebounceTimer();
	  		  is_debouncing = 0; // O tempo de proteção passou. Botão liberado!
	  	  }

	  	  // 4. Tratamento de recepção de comandos pela UART
	  	  if (Bsp_GetRxFlag()) {
	  		  Bsp_ClearRxFlag();
	  		  SerialCmd_ProcessByte(Bsp_GetRxByte());
	  	  }
	    }
  /* USER CODE END 3 */
=======
/* 1. Timer estourou? (flag == true) */
	if (Bsp_GetTimerFlag() == true)
	{
		/* 2. Limpa a flag */
		Bsp_ClearTimerFlag();

		/* 3. Leitura por polling do ADC */
		uint32_t rawAdc = Bsp_ReadAdcPolling();

		/* 4. Acumula a amostra */
		LevelSensor_NewSample(rawAdc);

		/* 5. Juntou as 20 amostras? */
		if (LevelSensor_IsReady())
		{
			/* 6. Imprime e reinicia o ciclo */
			uint8_t percentage = LevelSensor_GetPercentage();
			float voltage = LevelSensor_GetVoltage();
			uint32_t rawAvg = LevelSensor_GetRawAverage();

			printf("Nivel: %3d%% | Tensao: %.2f V | Media Bruta: %lu\r\n", percentage, voltage, rawAvg);

			/* Reinicia os acumuladores para o próximo segundo de leituras */
			LevelSensor_Init();
		}
	}

  /* USER CODE END 3 */
  }
>>>>>>> 2985d60bbe9537711bdbd0ed6291a5cbd366c7ea
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 216;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 9;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_7) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x0;
  MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
