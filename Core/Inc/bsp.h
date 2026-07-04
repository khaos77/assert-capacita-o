/**
 * @file Bsp.h
 * @brief Header de Acesso ao Hardware (ADC, PWM, Timers, EXTI, UART).
 */

#ifndef BSP_H
#define BSP_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Defines Locais ------------------------------------------------------------*/
/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/

/* Funções Públicas ----------------------------------------------------------*/
/**
 * @brief Inicializa o BSP, ativando Timers, PWM e UART IT.
 * @retval Nenhum.
 */
void Bsp_Init(void);

/**
 * @brief Lê o valor do ADC por polling.
 * @retval Valor de 12 bits lido do ADC.
 */
uint16_t Bsp_ReadAdcPolling(void);

/**
 * @brief Ajusta o duty cycle de um LED específico via PWM.
 * @param led: Índice do LED (1, 2 ou 3).
 * @param duty_percent: Duty cycle de 0 a 100%.
 * @retval Nenhum.
 */
void Bsp_SetPwm(uint8_t led, uint8_t duty_percent);

/**
 * @brief Inicia o timer dedicado de debounce.
 * @retval Nenhum.
 */
void Bsp_StartDebounceTimer(void);

/**
 * @brief Para o timer dedicado de debounce e zera o contador.
 * @retval Nenhum.
 */
void Bsp_StopDebounceTimer(void);

/**
 * @brief Verifica se o botão do usuário está fisicamente pressionado.
 * @retval 1 se pressionado, 0 se solto.
 */
uint8_t Bsp_ReadButtonPin(void);

/**
 * @brief Envia uma string pela UART no modo bloqueante.
 * @param str: Ponteiro para a string terminada em null.
 * @retval Nenhum.
 */
void Bsp_Print(const char* str);

/**
 * @brief Retorna e limpa a flag de disparo do ADC.
 * @retval 1 se o timer de amostragem estourou, 0 caso contrário.
 */
uint8_t Bsp_GetAdcTriggerFlag(void);
void Bsp_ClearAdcTriggerFlag(void);

/**
 * @brief Retorna e limpa a flag de EXTI do botão.
 * @retval 1 se a interrupção ocorreu, 0 caso contrário.
 */
uint8_t Bsp_GetExtiFlag(void);
void Bsp_ClearExtiFlag(void);

/**
 * @brief Retorna e limpa a flag do timer de debounce.
 * @retval 1 se o timer de debounce estourou, 0 caso contrário.
 */
uint8_t Bsp_GetDebounceFlag(void);
void Bsp_ClearDebounceFlag(void);

/**
 * @brief Retorna e limpa a flag de recepção da UART.
 * @retval 1 se chegou um byte, 0 caso contrário.
 */
uint8_t Bsp_GetRxFlag(void);
void Bsp_ClearRxFlag(void);

/**
 * @brief Retorna o último byte recebido pela UART.
 * @retval Byte lido.
 */
uint8_t Bsp_GetRxByte(void);

#endif /* BSP_H */
