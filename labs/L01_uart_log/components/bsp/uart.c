#include "uart.h"

#include <stdio.h>

#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/stream_buffer.h"
#include "freertos/task.h"
#include "sdkconfig.h"

static const char *TAG = "uart_bridge";

/* 2M baud：加大驱动缓冲与双环，减轻高峰丢字节 */
#define BUF_SIZE  (4096)
#define RING_SIZE (16384)
#define CHUNK     (1024)

static StreamBufferHandle_t s_net2uart;
static StreamBufferHandle_t s_uart2net;

void bsp_uart_init(void)
{
    uart_config_t uart_config = {
        .baud_rate = BRIDGE_UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    int intr_alloc_flags = 0;
#if CONFIG_UART_ISR_IN_IRAM
    intr_alloc_flags = ESP_INTR_FLAG_IRAM;
#endif

    ESP_ERROR_CHECK(uart_driver_install(BRIDGE_UART_PORT_NUM, BUF_SIZE * 2, BUF_SIZE, 0, NULL, intr_alloc_flags));
    ESP_ERROR_CHECK(uart_param_config(BRIDGE_UART_PORT_NUM, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(BRIDGE_UART_PORT_NUM, BRIDGE_UART_TXD, BRIDGE_UART_RXD,
                                 BRIDGE_UART_RTS, BRIDGE_UART_CTS));
}

int bsp_uart_write(const void *data, size_t len)
{
    return uart_write_bytes(BRIDGE_UART_PORT_NUM, data, len);
}

int bsp_uart_read(void *data, size_t max_len, uint32_t timeout_ms)
{
    return uart_read_bytes(BRIDGE_UART_PORT_NUM, data, max_len, pdMS_TO_TICKS(timeout_ms));
}

size_t bridge_net2uart_send(const void *data, size_t len)
{
    if (s_net2uart == NULL || data == NULL || len == 0) {
        return 0;
    }
    return xStreamBufferSend(s_net2uart, data, len, portMAX_DELAY);
}

size_t bridge_uart2net_receive(void *data, size_t max_len, uint32_t timeout_ms)
{
    if (s_uart2net == NULL || data == NULL || max_len == 0) {
        return 0;
    }
    return xStreamBufferReceive(s_uart2net, data, max_len, pdMS_TO_TICKS(timeout_ms));
}

static void uart_tx_task(void *arg)
{
    uint8_t buf[CHUNK];
    (void)arg;
    while (1) {
        size_t n = xStreamBufferReceive(s_net2uart, buf, sizeof(buf), portMAX_DELAY);
        if (n > 0) {
            bsp_uart_write(buf, n);
        }
    }
}

static void uart_rx_task(void *arg)
{
    uint8_t buf[CHUNK];
    (void)arg;
    while (1) {
        int n = bsp_uart_read(buf, sizeof(buf), 20);
        if (n > 0) {
            xStreamBufferSend(s_uart2net, buf, (size_t)n, portMAX_DELAY);
        }
    }
}

void bsp_uart_start(void)
{
    bsp_uart_init();

    s_net2uart = xStreamBufferCreate(RING_SIZE, 1);
    s_uart2net = xStreamBufferCreate(RING_SIZE, 1);
    if (s_net2uart == NULL || s_uart2net == NULL) {
        ESP_LOGE(TAG, "stream buffer create failed");
        abort();
    }

    xTaskCreate(uart_rx_task, "uart_rx", 3072, NULL, 5, NULL);
    xTaskCreate(uart_tx_task, "uart_tx", 3072, NULL, 5, NULL);
    ESP_LOGI(TAG, "UART bridge started (UART%d TX=%d RX=%d baud=%d ring=%d)",
             BRIDGE_UART_PORT_NUM, BRIDGE_UART_TXD, BRIDGE_UART_RXD,
             BRIDGE_UART_BAUD_RATE, RING_SIZE);
}
