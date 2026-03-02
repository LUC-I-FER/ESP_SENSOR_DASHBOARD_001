#ifndef LOGGER_H
#define LOGGER_H

void logger_task(void *pvParameters);
void mpu6050_task(void *pvParameters);
void dht_task(void *pvParameters);
void rfid_task(void *pvParameters);

#endif