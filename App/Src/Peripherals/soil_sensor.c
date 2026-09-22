/*
 * soil_sensor.c
 *
 *  Created on: Sep 3, 2026
 *      Author: Isabella Vecchi Ferreira
 */

#include "soil_sensor.h"


void soilSensor_init(void)
{
	hal_adc_calibrate();
}


uint32_t soilSensor_getUmidity_raw(void)
{
	uint32_t raw_reading = 0;

	hal_adc_start();
	raw_reading = hal_adc_read();
	hal_adc_stop();

	return raw_reading;
}


uint8_t soilSensor_getUmidity_percent(uint32_t raw_reading)
{
	uint8_t percent_umidity = 0;

	percent_umidity = raw_reading/100;
}
