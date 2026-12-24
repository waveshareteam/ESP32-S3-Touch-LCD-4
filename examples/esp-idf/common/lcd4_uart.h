#pragma once

#include "esp_board_periph.h"
#include "periph_uart.h"

// The console uses USB Serial/JTAG so UART1 has exclusive use of the RS485 pins.
static inline uart_port_t lcd4_rs485_start(void)
{
    void *handle = NULL;
    ESP_ERROR_CHECK(esp_board_periph_ref_handle("uart_rs485", &handle));
    return ((periph_uart_handle_t *)handle)->uart_num;
}
