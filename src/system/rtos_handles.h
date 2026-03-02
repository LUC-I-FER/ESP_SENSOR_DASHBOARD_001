#ifndef RTOS_HANDLES_H
#define RTOS_HANDLES_H

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "../system/data_types.h"

extern QueueHandle_t mpu6050Queue;
extern QueueHandle_t DHT12Queue;
extern QueueHandle_t RFIDQueue;

extern system_data_t g_system_data;
extern SemaphoreHandle_t g_data_mutex;

void shared_data_init();

#endif