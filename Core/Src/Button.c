/**
 * @file Button.c
 * @brief Implementação da máquina de estado de travamento do botão.
 */

/* Includes ------------------------------------------------------------------*/
#include "Button.h"

/* Defines Locais ------------------------------------------------------------*/
/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/
/* Funções Públicas ----------------------------------------------------------*/

static uint8_t system_active = 1;

void Button_Init(void) {
    system_active = 1;
}

void Button_Toggle(void) {
    system_active = !system_active;
}

uint8_t Button_IsActive(void) {
    return system_active;
}

/* Funções Locais ------------------------------------------------------------*/
