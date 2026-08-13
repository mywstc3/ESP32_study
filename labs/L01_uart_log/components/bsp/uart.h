#ifndef __UART_H__
#define __UART_H__

#include <stddef.h>
#include <stdint.h>
#include "driver/uart.h"

#define BRIDGE_UART_PORT_NUM   UART_NUM_1
#define BRIDGE_UART_TXD        4
#define BRIDGE_UART_RXD        5
#define BRIDGE_UART_BAUD_RATE  2000000

#define BRIDGE_UART_RTS        UART_PIN_NO_CHANGE
#define BRIDGE_UART_CTS        UART_PIN_NO_CHANGE

void bsp_uart_init(void);
void bsp_uart_start(void);
int bsp_uart_write(const void *data, size_t len);
int bsp_uart_read(void *data, size_t max_len, uint32_t timeout_ms);

/** TCP / app → UART TX path ring */
size_t bridge_net2uart_send(const void *data, size_t len);
/** UART RX path ring → TCP / app */
size_t bridge_uart2net_receive(void *data, size_t max_len, uint32_t timeout_ms);

#endif
