/**
 * @file Sampler.h
 * @brief Aquisição e filtragem das leituras do ADC.
 */

#ifndef SAMPLER_H
#define SAMPLER_H

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Defines Locais ------------------------------------------------------------*/
/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/

/* Funções Públicas ----------------------------------------------------------*/
/**
 * @brief Inicializa as variáveis do módulo de amostragem.
 * @retval Nenhum.
 */
void Sampler_Init(void);

/**
 * @brief Processa uma nova amostra. Ao atingir o limite, gera a média em porcentagem.
 * @param sample: Valor bruto lido do ADC de 12 bits.
 * @param out_percent: Ponteiro que receberá o valor em % caso a janela de filtragem conclua.
 * @retval 1 se uma nova média foi gerada, 0 caso contrário.
 */
uint8_t Sampler_ProcessSample(uint16_t sample, uint8_t* out_percent);

#endif /* SAMPLER_H */
