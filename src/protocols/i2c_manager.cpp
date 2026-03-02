#include "i2c_manager.h"

#define I2C_MASTER_SDA_IO 2
#define I2C_MASTER_SCL_IO 15
#define I2C_MASTER_FREQ_HZ 100000

i2c_port_t i2c_master_port = I2C_NUM_0;   // <-- DEFINITION HERE

void i2c_master_init(void)
{
    i2c_config_t conf = {};
    conf.mode = I2C_MODE_MASTER;
    conf.sda_io_num = I2C_MASTER_SDA_IO;
    conf.scl_io_num = I2C_MASTER_SCL_IO;
    conf.sda_pullup_en = GPIO_PULLUP_ENABLE;
    conf.scl_pullup_en = GPIO_PULLUP_ENABLE;
    conf.master.clk_speed = I2C_MASTER_FREQ_HZ;

    i2c_param_config(i2c_master_port, &conf);
    i2c_driver_install(i2c_master_port, conf.mode, 0, 0, 0);
}