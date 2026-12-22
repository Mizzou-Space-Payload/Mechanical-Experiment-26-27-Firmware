/*
 * logger_task.h
 *
 *  Created on: Dec 20, 2026
 *      Author: sir_l
 */


#ifndef LOGGER_TASK_H
#define LOGGER_TASK_H

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "sensor_task.h"

/* Data logging task */
void logger_task(void *pvParameters);

#endif // LOGGER_TASK_H

