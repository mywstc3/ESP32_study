#ifndef __WIFI_H__
#define __WIFI_H__

#include "cfg.h"

#define EXAMPLE_ESP_MAXIMUM_STA_RETRY  5
#define EXAMPLE_MAX_AP_CONN            10

#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT      BIT1

void wifi_init_sta(const conn_cfg_t *cfg);
void wifi_init_softap(const conn_cfg_t *cfg);
void wifi_AP_STA_init(const conn_cfg_t *cfg);

#endif