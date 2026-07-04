/**
 * @file LevelSensor.h
 * @brief Lógica de aquisição, média e conversão do nível do tanque
 */
#ifndef LEVEL_SENSOR_H
#define LEVEL_SENSOR_H

#include <stdint.h>
#include <stdbool.h>

#define SENSOR_SAMPLES_MAX 20
#define ADC_MAX_RESOLUTION 4095.0f
#define VCC_VOLTAGE        3.3f

void LevelSensor_Init(void);
void LevelSensor_NewSample(uint32_t rawValue);
bool LevelSensor_IsReady(void);
uint32_t LevelSensor_GetRawAverage(void);
float LevelSensor_GetVoltage(void);
uint8_t LevelSensor_GetPercentage(void);

#endif /* LEVEL_SENSOR_H */
