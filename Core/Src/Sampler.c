/**
 * @file Sampler.c
 * @brief Implementação do módulo de amostragem e filtragem.
 */

/* Includes ------------------------------------------------------------------*/
#include "Sampler.h"

/* Defines Locais ------------------------------------------------------------*/
#define SAMPLER_MAX_SAMPLES 100
#define ADC_RESOLUTION_MAX 4095

/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/
/* Funções Públicas ----------------------------------------------------------*/

static uint32_t accumulator = 0;
static uint8_t sample_count = 0;

void Sampler_Init(void) {
    accumulator = 0;
    sample_count = 0;
}

uint8_t Sampler_ProcessSample(uint16_t sample, uint8_t* out_percent) {
    accumulator += sample;
    sample_count++;

    if (sample_count >= SAMPLER_MAX_SAMPLES) {
        uint16_t avg = accumulator / SAMPLER_MAX_SAMPLES;
        *out_percent = (uint8_t)((avg * 100) / ADC_RESOLUTION_MAX);

        accumulator = 0;
        sample_count = 0;
        return 1;
    }
    return 0;
}

/* Funções Locais ------------------------------------------------------------*/
