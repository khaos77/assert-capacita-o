/**
 * @file LedPwm.h
 * @brief Gerenciamento dos estados e duty cycles dos LEDs.
 */

#ifndef LEDPWM_H
#define LEDPWM_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Defines Locais ------------------------------------------------------------*/
/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/

/* Funções Públicas ----------------------------------------------------------*/
/**
 * @brief Inicializa o controlador lógico dos LEDs.
 * @retval Nenhum.
 */
void LedPwm_Init(void);

/**
 * @brief Seleciona qual LED (1, 2 ou 3) o potenciômetro deve manipular.
 * @param led_index: Índice do LED (1 a 3).
 * @retval Nenhum.
 */
void LedPwm_SelectLed(uint8_t led_index);

/**
 * @brief Aplica a porcentagem lida do potenciômetro ao LED selecionado.
 * @param percent: Valor de intensidade de 0 a 100%.
 * @retval Nenhum.
 */
void LedPwm_UpdateSelected(uint8_t percent);

/**
 * @brief Retorna o duty atual de um LED específico para a função de Print.
 * @param led_index: Índice do LED.
 * @retval Duty cycle atual de 0 a 100%.
 */
uint8_t LedPwm_GetDuty(uint8_t led_index);

#endif /* LEDPWM_H */
