/**
 * @file Bsp.c
 * @brief Implementação do acesso ao hardware.
 */

/* Includes ------------------------------------------------------------------*/
#include "Bsp.h"
#include "main.h"
#include <string.h>

/* Defines Locais ------------------------------------------------------------*/
#define PWM_MAX_DUTY 1000       /* Período configurado no MX = 999 */
#define DEBOUNCE_PERIOD 49999   /* 50ms com prescaler de 1MHz */
#define ADC_TIMEOUT 10

/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/
/* Funções Públicas ----------------------------------------------------------*/

extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern TIM_HandleTypeDef htim6;
extern TIM_HandleTypeDef htim7;
extern TIM_HandleTypeDef htim12;
extern UART_HandleTypeDef huart3;

static volatile uint8_t flag_adc_trigger = 0;
static volatile uint8_t flag_exti = 0;
static volatile uint8_t flag_debounce = 0;
static volatile uint8_t flag_rx = 0;
static volatile uint8_t rx_buffer = 0;

void Bsp_Init(void) {
    HAL_TIM_Base_Start_IT(&htim6);

    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim12, TIM_CHANNEL_1);

    HAL_UART_Receive_IT(&huart3, (uint8_t*)&rx_buffer, 1);
}

uint16_t Bsp_ReadAdcPolling(void) {
    uint16_t val = 0;
    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, ADC_TIMEOUT) == HAL_OK) {
        val = HAL_ADC_GetValue(&hadc1);
    }
    return val;
}

void Bsp_SetPwm(uint8_t led, uint8_t duty_percent) {
    uint32_t ccr_val = (duty_percent > 100) ? PWM_MAX_DUTY : (duty_percent * 10);

    if (led == 1) {
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, ccr_val);
    } else if (led == 2) {
        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, ccr_val);
    } else if (led == 3) {
        __HAL_TIM_SET_COMPARE(&htim12, TIM_CHANNEL_1, ccr_val);
    }
}

void Bsp_StartDebounceTimer(void) {
    __HAL_TIM_SET_AUTORELOAD(&htim7, DEBOUNCE_PERIOD);
    __HAL_TIM_SET_COUNTER(&htim7, 0);
    HAL_TIM_Base_Start_IT(&htim7);
}

void Bsp_StopDebounceTimer(void) {
    HAL_TIM_Base_Stop_IT(&htim7);
}

uint8_t Bsp_ReadButtonPin(void) {
    return (HAL_GPIO_ReadPin(USER_Btn_GPIO_Port, USER_Btn_Pin) == GPIO_PIN_SET) ? 1 : 0;
}

void Bsp_Print(const char* str) {
    HAL_UART_Transmit(&huart3, (uint8_t*)str, strlen(str), HAL_MAX_DELAY);
}

uint8_t Bsp_GetAdcTriggerFlag(void) { return flag_adc_trigger; }
void Bsp_ClearAdcTriggerFlag(void) { flag_adc_trigger = 0; }

uint8_t Bsp_GetExtiFlag(void) { return flag_exti; }
void Bsp_ClearExtiFlag(void) { flag_exti = 0; }

uint8_t Bsp_GetDebounceFlag(void) { return flag_debounce; }
void Bsp_ClearDebounceFlag(void) { flag_debounce = 0; }

uint8_t Bsp_GetRxFlag(void) { return flag_rx; }
void Bsp_ClearRxFlag(void) { flag_rx = 0; }
uint8_t Bsp_GetRxByte(void) { return rx_buffer; }

/* Funções Locais (Callbacks da HAL) -----------------------------------------*/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        flag_adc_trigger = 1;
    } else if (htim->Instance == TIM7) {
        flag_debounce = 1;
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == USER_Btn_Pin) {
        flag_exti = 1;
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART3) {
        flag_rx = 1;
        HAL_UART_Receive_IT(&huart3, (uint8_t*)&rx_buffer, 1);
    }
}
