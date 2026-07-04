/**
 * @file SerialCmd.h
 * @brief Interpreta comandos via USART para seleção de LED.
 */

#ifndef SERIALCMD_H
#define SERIALCMD_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Defines Locais ------------------------------------------------------------*/
/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/

/* Funções Públicas ----------------------------------------------------------*/
/**
 * @brief Inicializa o parser de comandos seriais.
 * @retval Nenhum.
 */
void SerialCmd_Init(void);

/**
 * @brief Processa de forma não bloqueante os bytes recebidos buscando "LEDx".
 * @param byte: Byte recebido da USART3.
 * @retval Nenhum.
 */
void SerialCmd_ProcessByte(uint8_t byte);

#endif /* SERIALCMD_H */
