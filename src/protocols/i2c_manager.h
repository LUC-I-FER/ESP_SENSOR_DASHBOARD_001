#ifndef I2C_MANAGER_H
#define I2C_MANAGER_H

#include "driver/i2c.h"

void i2c_master_init(void);

extern i2c_port_t i2c_master_port;

#endif