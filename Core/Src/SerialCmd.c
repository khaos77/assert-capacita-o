/**
 * @file SerialCmd.c
 * @brief Implementação da máquina de estados para parsing de texto.
 */

/* Includes ------------------------------------------------------------------*/
#include "SerialCmd.h"
#include "LedPwm.h"

/* Defines Locais ------------------------------------------------------------*/
/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/
/* Funções Públicas ----------------------------------------------------------*/

static uint8_t rx_state = 0;

void SerialCmd_Init(void) {
    rx_state = 0;
}

void SerialCmd_ProcessByte(uint8_t byte) {
    if (rx_state == 0 && byte == 'L') {
        rx_state = 1;
    } else if (rx_state == 1 && byte == 'E') {
        rx_state = 2;
    } else if (rx_state == 2 && byte == 'D') {
        rx_state = 3;
    } else if (rx_state == 3) {
        if (byte >= '1' && byte <= '3') {
            LedPwm_SelectLed(byte - '0');
        }
        rx_state = 0;
    } else {
        rx_state = 0;
    }
}

/* Funções Locais ------------------------------------------------------------*/
