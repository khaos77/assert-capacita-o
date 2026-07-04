/**
 * @file Bsp.c
 * @brief Implementação da interface de hardware usando a HAL
 */
#include "Bsp.h"
#include "adc.h"
#include "tim.h"
#include "usart.h"

/* Variável volátil pois é alterada dentro da interrupção (ISR) */
static volatile bool timerFlag = false;

void Bsp_Init(void) {


}

void Bsp_StartTimerInterrupt(void) {
    HAL_TIM_Base_Start_IT(&htim6);
}

bool Bsp_GetTimerFlag(void) {
    return timerFlag;
}

void Bsp_ClearTimerFlag(void) {
    timerFlag = false;
}

uint32_t Bsp_ReadAdcPolling(void) {
    uint32_t adcValue = 0;

    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK) {
        adcValue = HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);

    return adcValue;
}

/* Callback chamada automaticamente pela HAL quando o TIM6 estoura */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM6) {
        timerFlag = true;
    }
}

/* Redirecionamento do printf para a USART */
int _write(int file, char *ptr, int len) {
    HAL_UART_Transmit(&huart3, (uint8_t*)ptr, len, HAL_MAX_DELAY);
    return len;
}
