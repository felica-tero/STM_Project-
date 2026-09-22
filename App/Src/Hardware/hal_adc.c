/*
 * hal_adc.c
 *
 *  Created on: Sep 7, 2026
 *      Author: Isabella Vecchi Ferreira
 */


#include "hal_adc.h"

#include "stm32l0xx_hal.h"
#include "adc.h"


extern ADC_HandleTypeDef hadc;


uint8_t hal_adc_calibrate(void)
{
	uint8_t result = HAL_ADC_ERROR;

	if (HAL_OK == HAL_ADCEx_Calibration_Start(&hadc, ADC_SINGLE_ENDED))
		result = HAL_ADC_OK;

	return result;
}


void hal_adc_start(void)
{
	HAL_ADC_Start(&hadc);
}


uint32_t hal_adc_read(void)
{
	uint32_t adc_val = 0;

	if (HAL_ADC_PollForConversion(&hadc, 100) == HAL_OK)
		adc_val = HAL_ADC_GetValue(&hadc);

	return adc_val;
}


void hal_adc_stop(void)
{
	HAL_ADC_Stop(&hadc);
}
