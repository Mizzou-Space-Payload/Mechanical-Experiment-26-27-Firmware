/*
 * i2c_bus.h
 *
 *  Created on: Dec 20, 2026
 *      Author: sir_l
 */
 
#ifndef MAIN_COMMON_I2C_BUS_H_
#define MAIN_COMMON_I2C_BUS_H_

#include "driver/i2c_master.h"
#include "esp_err.h"


esp_err_t i2c_bus_init(void); //Creates shared i2c bus

i2c_master_bus_handle_t i2c_bus_get_handle(void); //returns the handle for the already created bus

#endif /* MAIN_COMMON_I2C_BUS_H_ */
