/*
 * spi_bus.h
 *
 *  Created on: Dec 20, 2026
 *      Author: sir_l
 */
 
#ifndef MAIN_COMMON_SPI_BUS_H_
#define MAIN_COMMON_SPI_BUS_H_

#include "driver/spi_master.h"
#include "esp_err.h"
#include "esp_log.h"


/*Initializes the shared SPI bus.*/
esp_err_t spi_bus_init(void);


/*Returns the SPI host used by the shared bus.
Device drivers use this host when registering their devices*/
esp_err_t spi_bus_get_host(spi_host_device_t *spi_handle);

#endif /* MAIN_COMMON_SPI_BUS_H_ */
