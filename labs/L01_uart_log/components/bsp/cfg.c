#include "cfg.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "esp_err.h"
#include "esp_log.h"
#include "nvs.h"
#include "nvs_flash.h"

#define DEF_STA_SSID   "WIT-RDK-5G"
#define DEF_STA_PASS   "wtznwtznrdk5g"
#define DEF_AP_SSID    "ESP32-test-wifi"
#define DEF_AP_PASS    "12345678"
#define DEF_AP_IP      "192.168.4.1"
#define DEF_AP_CHANNEL 1
#define DEF_TCP_PORT   3333

static const char *TAG = "cfg";
static const char *NVS_NS = "conn";

void cfg_set_default(conn_cfg_t *out)
{
    memset(out, 0, sizeof(*out));
    strncpy(out->sta_ssid, DEF_STA_SSID, sizeof(out->sta_ssid) - 1);
    strncpy(out->sta_pass, DEF_STA_PASS, sizeof(out->sta_pass) - 1);
    strncpy(out->ap_ssid, DEF_AP_SSID, sizeof(out->ap_ssid) - 1);
    strncpy(out->ap_pass, DEF_AP_PASS, sizeof(out->ap_pass) - 1);
    strncpy(out->ap_ip, DEF_AP_IP, sizeof(out->ap_ip) - 1);
    out->ap_channel = DEF_AP_CHANNEL;
    out->tcp_port = DEF_TCP_PORT;
}

esp_err_t cfg_save(const conn_cfg_t *in)
{
    nvs_handle_t h;
    esp_err_t err = nvs_open(NVS_NS, NVS_READWRITE, &h);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "nvs_open save: %s", esp_err_to_name(err));
        return err;
    }

    err = nvs_set_str(h, "sta_ssid", in->sta_ssid);
    if (err == ESP_OK) {
        err = nvs_set_str(h, "sta_pass", in->sta_pass);
    }
    if (err == ESP_OK) {
        err = nvs_set_str(h, "ap_ssid", in->ap_ssid);
    }
    if (err == ESP_OK) {
        err = nvs_set_str(h, "ap_pass", in->ap_pass);
    }
    if (err == ESP_OK) {
        err = nvs_set_str(h, "ap_ip", in->ap_ip);
    }
    if (err == ESP_OK) {
        err = nvs_set_u8(h, "ap_channel", (uint8_t)in->ap_channel);
    }
    if (err == ESP_OK) {
        err = nvs_set_u16(h, "tcp_port", (uint16_t)in->tcp_port);
    }
    if (err == ESP_OK) {
        err = nvs_commit(h);
    }

    nvs_close(h);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "cfg_save: %s", esp_err_to_name(err));
    } else {
        ESP_LOGI(TAG, "saved: sta=%s ap=%s ap_ip=%s tcp=%d",
                 in->sta_ssid, in->ap_ssid, in->ap_ip, in->tcp_port);
    }
    return err;
}

static esp_err_t get_str_or_def(nvs_handle_t h, const char *key,
                                char *dst, size_t dst_sz, const char *def)
{
    size_t len = dst_sz;
    esp_err_t err = nvs_get_str(h, key, dst, &len);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        strncpy(dst, def, dst_sz - 1);
        dst[dst_sz - 1] = '\0';
        return ESP_ERR_NVS_NOT_FOUND;
    }
    return err;
}

esp_err_t cfg_load(conn_cfg_t *out)
{
    cfg_set_default(out);

    nvs_handle_t h;
    esp_err_t err = nvs_open(NVS_NS, NVS_READONLY, &h);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        ESP_LOGW(TAG, "namespace missing, write defaults");
        return cfg_save(out);
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "nvs_open load: %s", esp_err_to_name(err));
        return err;
    }

    bool need_save = false;

    err = get_str_or_def(h, "sta_ssid", out->sta_ssid, sizeof(out->sta_ssid), DEF_STA_SSID);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        need_save = true;
    } else if (err != ESP_OK) {
        goto fail;
    }

    err = get_str_or_def(h, "sta_pass", out->sta_pass, sizeof(out->sta_pass), DEF_STA_PASS);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        need_save = true;
    } else if (err != ESP_OK) {
        goto fail;
    }

    err = get_str_or_def(h, "ap_ssid", out->ap_ssid, sizeof(out->ap_ssid), DEF_AP_SSID);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        need_save = true;
    } else if (err != ESP_OK) {
        goto fail;
    }

    err = get_str_or_def(h, "ap_pass", out->ap_pass, sizeof(out->ap_pass), DEF_AP_PASS);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        need_save = true;
    } else if (err != ESP_OK) {
        goto fail;
    }

    err = get_str_or_def(h, "ap_ip", out->ap_ip, sizeof(out->ap_ip), DEF_AP_IP);
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        need_save = true;
    } else if (err != ESP_OK) {
        goto fail;
    }

    {
        uint8_t ch = DEF_AP_CHANNEL;
        err = nvs_get_u8(h, "ap_channel", &ch);
        if (err == ESP_ERR_NVS_NOT_FOUND) {
            need_save = true;
        } else if (err != ESP_OK) {
            goto fail;
        } else {
            out->ap_channel = ch;
        }
    }

    {
        uint16_t port = DEF_TCP_PORT;
        err = nvs_get_u16(h, "tcp_port", &port);
        if (err == ESP_ERR_NVS_NOT_FOUND) {
            need_save = true;
        } else if (err != ESP_OK) {
            goto fail;
        } else {
            out->tcp_port = port;
        }
    }

    nvs_close(h);
    ESP_LOGI(TAG, "loaded: sta=%s ap=%s ap_ip=%s ch=%u tcp=%u",
             out->sta_ssid, out->ap_ssid, out->ap_ip,
             (unsigned)out->ap_channel, (unsigned)out->tcp_port);

    if (need_save) {
        return cfg_save(out);
    }
    return ESP_OK;

fail:
    nvs_close(h);
    ESP_LOGE(TAG, "cfg_load fail: %s", esp_err_to_name(err));
    return err;
}
