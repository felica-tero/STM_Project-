/*
 * hal_adc.h
 *
 *  Created on: Sep 7, 2026
 *      Author: Isabella Vecchi Ferreira
 */

#ifndef INC_HARDWARE_HAL_ADC_H_
#define INC_HARDWARE_HAL_ADC_H_

#include <stdint.h>


typedef enum hal_adc_status_e
{
	HAL_ADC_OK=0,
	HAL_ADC_ERROR,
} hal_adc_status_t;


uint8_t hal_adc_calibrate(void);

void hal_adc_start(void);
uint32_t hal_adc_read(void);
void hal_adc_stop(void);

#endif /* INC_HARDWARE_HAL_ADC_H_ */
