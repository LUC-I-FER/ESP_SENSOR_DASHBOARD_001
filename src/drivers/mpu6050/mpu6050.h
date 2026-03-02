#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>
#include <stdbool.h>
#include "system/data_types.h"

bool mpu6050_init(void);
bool mpu6050_read(mpu6050_data_t *data);
void i2c_scan(void);

#endif