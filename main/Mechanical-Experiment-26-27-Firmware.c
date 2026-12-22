#include <stdio.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "esp_err.h"
#include "esp_log.h"

#include "i2c_bus.h"
#include "spi_bus.h"

#include "sensor_task.h"
#include "logger_task.h"


/*
Main should:
- Initialize I2C bus using i2c_bus.h
- Initialize SPI bus using spi_bus.h
- Initialize the i2c multiplexer
- Initialize all four NPI-19 pressure sensors
- Initialize and mount the microSD card
- Create the sensor measurement queue
- Create the sensor acquisition task
- Create the data logging task
*/


void app_main(void)
{
	
}