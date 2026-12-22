/*
 * sensor_task.h
 *
 *  Created on: Dec 20, 2026
 *      Author: sir_l
 */


#ifndef SENSOR_TASK_H
#define SENSOR_TASK_H

#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

/* Pressure measurement packet */
typedef struct {
    uint32_t timestamp_us;

    float pressure_1;
    float pressure_2;
    float pressure_3;
    float pressure_4;

} pressure_packet_t;

/* Pressure acquisition task */
void sensor_task(void *pvParameters);

#endif
