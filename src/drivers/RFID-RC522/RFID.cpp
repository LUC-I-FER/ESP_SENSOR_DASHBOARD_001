#include "RFID.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define RFID_CS 5
#define RFID_RST 22

static spi_device_handle_t rfid_spi;

esp_err_t RFID_init(void)
{
    printf("[RFID] Init Start\n");

    spi_bus_config_t buscfg = {};
    buscfg.mosi_io_num = 23;
    buscfg.miso_io_num = 19;
    buscfg.sclk_io_num = 18;
    buscfg.quadwp_io_num = -1;
    buscfg.quadhd_io_num = -1;

    esp_err_t ret;

    // Initialize SPI Bus
    ret = spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO);

    if (ret == ESP_ERR_INVALID_STATE)
    {
        // Bus already initialized — not an error in RTOS systems
        printf("[RFID] SPI bus already initialized\n");
    }
    else if (ret != ESP_OK)
    {
        printf("[RFID] SPI bus init FAILED: %d\n", ret);
        return ret;
    }
    else
    {
        printf("[RFID] SPI bus initialized\n");
    }

    spi_device_interface_config_t devcfg = {};
    devcfg.clock_speed_hz = 1000000;
    devcfg.mode = 0;
    devcfg.spics_io_num = RFID_CS;
    devcfg.queue_size = 7;

    ret = spi_bus_add_device(SPI2_HOST, &devcfg, &rfid_spi);

    if (ret != ESP_OK)
    {
        printf("[RFID] SPI device add FAILED: %d\n", ret);
        return ret;
    }

    printf("[RFID] Init SUCCESS\n");

    return ESP_OK;
}

static void rfid_write(uint8_t reg, uint8_t value)
{
    uint8_t tx[2];

    tx[0] = (reg << 1) & 0x7E;
    tx[1] = value;

    spi_transaction_t t = {};
    t.length = 16;   // 2 bytes = 16 bits
    t.tx_buffer = tx;

    spi_device_transmit(rfid_spi, &t);
}

static uint8_t rfid_read(uint8_t reg)
{
    uint8_t tx[2];
    uint8_t rx[2];

    tx[0] = ((reg << 1) & 0x7E) | 0x80;
    tx[1] = 0x00;

    spi_transaction_t t = {};
    t.length = 16;
    t.tx_buffer = tx;
    t.rx_buffer = rx;

    spi_device_transmit(rfid_spi, &t);

    return rx[1];
}

esp_err_t RFID_request(uint8_t *tag_type){
    rfid_write(0x01, 0x0C); // CommandReg: Transceive
    rfid_write(0x09, 0x26); // FIFODataReg: REQA
    rfid_write(0x0D, 0x78); // Start transmission

    vTaskDelay(pdMS_TO_TICKS(10));

    *tag_type = rfid_read(0x09); // read response

    return ESP_OK;
}

esp_err_t RFID_get_uid(uint8_t *uid){
    rfid_write(0x01, 0x0C);
    rfid_write(0x09, 0x93);
    rfid_write(0x09, 0x20);
    rfid_write(0x0D, 0x87);

    vTaskDelay(pdMS_TO_TICKS(10));

    for(int i = 0; i < 5; i++)
    {
        uid[i] = rfid_read(0x09);
    }

    return ESP_OK;
}