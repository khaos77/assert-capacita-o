/**
 * @file Bsp.h
 * @brief Interface de hardware para ADC, Timer e UART
 */
#ifndef BSP_H
#define BSP_H

#include <stdint.h>
#include <stdbool.h>

/* Inicializa periféricos customizados (se necessário além do CubeMX) */
void Bsp_Init(void);

/* Funções de controle do Timer */
void Bsp_StartTimerInterrupt(void);
bool Bsp_GetTimerFlag(void);
void Bsp_ClearTimerFlag(void);

/* Função de leitura do ADC */
uint32_t Bsp_ReadAdcPolling(void);

#endif /* BSP_H */
