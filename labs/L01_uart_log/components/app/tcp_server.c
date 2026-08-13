#include "tcp_server.h"

#include <errno.h>
#include <stdint.h>
#include <string.h>
#include <sys/param.h>

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/err.h"
#include "lwip/netdb.h"
#include "lwip/sockets.h"
#include "lwip/sys.h"
#include "uart.h"

#define KEEPALIVE_IDLE     5
#define KEEPALIVE_INTERVAL 5
#define KEEPALIVE_COUNT    3

static const char *TAG = "tcp_bridge";

static volatile int s_client_sock = -1;

/** TCP → ring → UART */
static void tcp_to_uart_loop(int sock)
{
    uint8_t rx_buffer[256];

    do {
        int len = recv(sock, rx_buffer, sizeof(rx_buffer), 0);
        if (len < 0) {
            ESP_LOGE(TAG, "recv error: errno %d", errno);
            break;
        }
        if (len == 0) {
            ESP_LOGW(TAG, "connection closed");
            break;
        }
        ESP_LOGD(TAG, "TCP→UART %d bytes", len);
        bridge_net2uart_send(rx_buffer, (size_t)len);
    } while (1);
}

/** ring → TCP */
static void tcp_tx_task(void *arg)
{
    uint8_t buf[256];
    (void)arg;

    while (1) {
        size_t n = bridge_uart2net_receive(buf, sizeof(buf), 20);
        int sock = s_client_sock;
        if (n == 0 || sock < 0) {
            continue;
        }

        size_t left = n;
        while (left > 0) {
            int written = send(sock, buf + (n - left), left, 0);
            if (written < 0) {
                ESP_LOGE(TAG, "send error: errno %d", errno);
                break;
            }
            left -= (size_t)written;
        }
    }
}

static void tcp_server_task(void *pvParameters)
{
    uint16_t port = (uint16_t)(uintptr_t)pvParameters;
    char addr_str[64];
    int addr_family = AF_INET;
    int ip_protocol = 0;
    int keepAlive = 1;
    int keepIdle = KEEPALIVE_IDLE;
    int keepInterval = KEEPALIVE_INTERVAL;
    int keepCount = KEEPALIVE_COUNT;
    struct sockaddr_storage dest_addr;

    memset(&dest_addr, 0, sizeof(dest_addr));
    struct sockaddr_in *dest_addr_ip4 = (struct sockaddr_in *)&dest_addr;
    dest_addr_ip4->sin_addr.s_addr = htonl(INADDR_ANY);
    dest_addr_ip4->sin_family = AF_INET;
    dest_addr_ip4->sin_port = htons(port);
    ip_protocol = IPPROTO_IP;

    int listen_sock = socket(addr_family, SOCK_STREAM, ip_protocol);
    if (listen_sock < 0) {
        ESP_LOGE(TAG, "Unable to create socket: errno %d", errno);
        vTaskDelete(NULL);
        return;
    }

    int opt = 1;
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    ESP_LOGI(TAG, "Socket created");

    int err = bind(listen_sock, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
    if (err != 0) {
        ESP_LOGE(TAG, "Socket unable to bind: errno %d", errno);
        goto CLEAN_UP;
    }
    ESP_LOGI(TAG, "Socket bound, port %u", (unsigned)port);

    err = listen(listen_sock, 1);
    if (err != 0) {
        ESP_LOGE(TAG, "Error occurred during listen: errno %d", errno);
        goto CLEAN_UP;
    }

    while (1) {
        ESP_LOGI(TAG, "Socket listening");

        struct sockaddr_storage source_addr;
        socklen_t addr_len = sizeof(source_addr);
        int sock = accept(listen_sock, (struct sockaddr *)&source_addr, &addr_len);
        if (sock < 0) {
            ESP_LOGE(TAG, "Unable to accept connection: errno %d", errno);
            break;
        }

        setsockopt(sock, SOL_SOCKET, SO_KEEPALIVE, &keepAlive, sizeof(int));
        setsockopt(sock, IPPROTO_TCP, TCP_KEEPIDLE, &keepIdle, sizeof(int));
        setsockopt(sock, IPPROTO_TCP, TCP_KEEPINTVL, &keepInterval, sizeof(int));
        setsockopt(sock, IPPROTO_TCP, TCP_KEEPCNT, &keepCount, sizeof(int));

        if (source_addr.ss_family == PF_INET) {
            inet_ntoa_r(((struct sockaddr_in *)&source_addr)->sin_addr, addr_str, sizeof(addr_str) - 1);
        } else {
            addr_str[0] = '\0';
        }
        ESP_LOGI(TAG, "Socket accepted: %s", addr_str);

        s_client_sock = sock;
        tcp_to_uart_loop(sock);
        s_client_sock = -1;

        shutdown(sock, 0);
        close(sock);
    }

CLEAN_UP:
    close(listen_sock);
    vTaskDelete(NULL);
}

void tcp_server_start(uint16_t port)
{
    xTaskCreate(tcp_tx_task, "tcp_tx", 4096, NULL, 5, NULL);
    xTaskCreate(tcp_server_task, "tcp_server", 4096, (void *)(uintptr_t)port, 5, NULL);
    ESP_LOGI(TAG, "TCP bridge started on port %u", (unsigned)port);
}
