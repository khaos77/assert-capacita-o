/**
 * @file LevelSensor.c
 * @brief Implementação dos cálculos do sensor
 */
#include "LevelSensor.h"

static uint32_t accumulator = 0;
static uint8_t sampleCount = 0;
static uint32_t currentAverage = 0;

void LevelSensor_Init(void) {
    accumulator = 0;
    sampleCount = 0;
    currentAverage = 0;
}

void LevelSensor_NewSample(uint32_t rawValue) {
    if (sampleCount < SENSOR_SAMPLES_MAX) {
        accumulator += rawValue;
        sampleCount++;
    }
}

bool LevelSensor_IsReady(void) {
    if (sampleCount >= SENSOR_SAMPLES_MAX) {
        currentAverage = accumulator / SENSOR_SAMPLES_MAX;
        return true;
    }
    return false;
}

uint32_t LevelSensor_GetRawAverage(void) {
    return currentAverage;
}

float LevelSensor_GetVoltage(void) {
    return (VCC_VOLTAGE * (float)currentAverage) / ADC_MAX_RESOLUTION;
}

uint8_t LevelSensor_GetPercentage(void) {
    return (uint8_t)(((currentAverage * 100) / (uint32_t)ADC_MAX_RESOLUTION));
}
