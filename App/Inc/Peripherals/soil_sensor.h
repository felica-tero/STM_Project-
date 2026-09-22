/*
 * soil_sensor.h
 *
 *  Created on: Sep 3, 2026
 *      Author: Isabella Vecchi Ferreira
 */

#ifndef INC_PERIPHERALS_SOIL_SENSOR_H_
#define INC_PERIPHERALS_SOIL_SENSOR_H_

#include "hal_adc.h"

void soilSensor_init(void);

uint32_t soilSensor_getUmidity_raw(void);
uint8_t soilSensor_getUmidity_percent(uint32_t raw_reading);

#endif /* INC_PERIPHERALS_SOIL_SENSOR_H_ */
