/**
 * @file LedPwm.c
 * @brief Implementação da lógica de controle de PWM dos LEDs.
 */

/* Includes ------------------------------------------------------------------*/
#include "LedPwm.h"
#include "Bsp.h"

/* Defines Locais ------------------------------------------------------------*/
#define LED_MIN_INDEX 1
#define LED_MAX_INDEX 3

/* Constantes ----------------------------------------------------------------*/
/* Estruturas de Dados Locais ------------------------------------------------*/
/* Protótipos Locais ---------------------------------------------------------*/
/* Funções Públicas ----------------------------------------------------------*/

static uint8_t selected_led = LED_MIN_INDEX;
static uint8_t duties[LED_MAX_INDEX] = {0, 0, 0};

void LedPwm_Init(void) {
    selected_led = LED_MIN_INDEX;
    for(uint8_t i = 0; i < LED_MAX_INDEX; i++) {
        duties[i] = 0;
        Bsp_SetPwm(i + 1, 0);
    }
}

void LedPwm_SelectLed(uint8_t led_index) {
    if (led_index >= LED_MIN_INDEX && led_index <= LED_MAX_INDEX) {
        selected_led = led_index;
    }
}

void LedPwm_UpdateSelected(uint8_t percent) {
    duties[selected_led - 1] = percent;
    Bsp_SetPwm(selected_led, percent);
}

uint8_t LedPwm_GetDuty(uint8_t led_index) {
    if (led_index >= LED_MIN_INDEX && led_index <= LED_MAX_INDEX) {
        return duties[led_index - 1];
    }
    return 0;
}

/* Funções Locais ------------------------------------------------------------*/
