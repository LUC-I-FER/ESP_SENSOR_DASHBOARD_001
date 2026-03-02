#include "sender.h"

void uart_dma_init(){

    uart_config_t uart_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_APB,
    };

    uart_driver_install(UART_PORT_NUM, BUF_SIZE, 0, 0, NULL, 0);
    uart_param_config(UART_PORT_NUM, &uart_config);
    uart_set_pin(UART_PORT_NUM, TX_PIN, RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);    

}

// void uart_send_task(void arg*){
//     char buffer[128];
//     int counter = 0;

//     while(1){
//         int len = sprintf(buffer, "Sensor data #%d\n", counter++);
//         uart_write_bytes(UART_PORT_NUM, buffer, len);
//         vTaskDelay(500, portTick_PERIOD_MS);
//     }
// }