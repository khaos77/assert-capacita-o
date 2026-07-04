/**
 * @file Button.h
 * @brief Gerenciamento do estado de congelamento por botão.
 */

#ifndef BUTTON_H
#define BUTTON_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Defines Locais ------------------------------------------------------------*/
/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/

/* Funções Públicas ----------------------------------------------------------*/
/**
 * @brief Inicializa o controle lógico do botão.
 * @retval Nenhum.
 */
void Button_Init(void);

/**
 * @brief Alterna o estado de operação (Ativo / Congelado).
 * @retval Nenhum.
 */
void Button_Toggle(void);

/**
 * @brief Verifica o estado de atualização do sistema.
 * @retval 1 se ativo, 0 se bloqueado (frozen).
 */
uint8_t Button_IsActive(void);

#endif /* BUTTON_H */
