#ifndef __CFG_H__
#define __CFG_H__

#include "esp_err.h"

#define CFG_SSID_MAX 32
#define CFG_PASS_MAX 64
#define CFG_IP_MAX   16

typedef struct {
    char sta_ssid[CFG_SSID_MAX];
    char sta_pass[CFG_PASS_MAX];
    char ap_ssid[CFG_SSID_MAX];
    char ap_pass[CFG_PASS_MAX];
    char ap_ip[CFG_IP_MAX];   /* SoftAP 本机 IP，默认 192.168.4.1 */
    int ap_channel;
    int tcp_port;
} conn_cfg_t;

void cfg_set_default(conn_cfg_t *out);
esp_err_t cfg_save(const conn_cfg_t *in);
esp_err_t cfg_load(conn_cfg_t *out);

#endif
