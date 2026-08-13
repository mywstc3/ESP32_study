#include "http_cfg.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cfg.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "http_cfg";

static void fill_netif_ip(const char *ifkey, char *out, size_t out_len)
{
    out[0] = '\0';
    esp_netif_t *netif = esp_netif_get_handle_from_ifkey(ifkey);
    if (netif == NULL) {
        return;
    }
    esp_netif_ip_info_t info;
    if (esp_netif_get_ip_info(netif, &info) != ESP_OK) {
        return;
    }
    snprintf(out, out_len, IPSTR, IP2STR(&info.ip));
}

static void url_decode_inplace(char *s)
{
    char *src = s;
    char *dst = s;
    while (*src) {
        if (*src == '+') {
            *dst++ = ' ';
            src++;
        } else if (*src == '%' && src[1] && src[2]) {
            char hex[3] = {src[1], src[2], '\0'};
            *dst++ = (char)strtol(hex, NULL, 16);
            src += 3;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = '\0';
}

/** 从 application/x-www-form-urlencoded 取字段（简易，字段不重复） */
static bool form_get(const char *body, const char *key, char *out, size_t out_len)
{
    size_t key_len = strlen(key);
    const char *p = body;
    while (p && *p) {
        if (strncmp(p, key, key_len) == 0 && p[key_len] == '=') {
            p += key_len + 1;
            size_t i = 0;
            while (*p && *p != '&' && i + 1 < out_len) {
                out[i++] = *p++;
            }
            out[i] = '\0';
            url_decode_inplace(out);
            return true;
        }
        p = strchr(p, '&');
        if (p) {
            p++;
        }
    }
    out[0] = '\0';
    return false;
}

static void reboot_later(void *arg)
{
    (void)arg;
    vTaskDelay(pdMS_TO_TICKS(800));
    esp_restart();
}

static esp_err_t root_get_handler(httpd_req_t *req)
{
    conn_cfg_t cfg;
    cfg_load(&cfg);

    char sta_ip[32] = {0};
    char ap_ip_now[32] = {0};
    fill_netif_ip("WIFI_STA_DEF", sta_ip, sizeof(sta_ip));
    fill_netif_ip("WIFI_AP_DEF", ap_ip_now, sizeof(ap_ip_now));
    if (sta_ip[0] == '\0') {
        strncpy(sta_ip, "(no STA)", sizeof(sta_ip) - 1);
    }
    if (ap_ip_now[0] == '\0') {
        strncpy(ap_ip_now, cfg.ap_ip, sizeof(ap_ip_now) - 1);
    }

    httpd_resp_set_type(req, "text/html; charset=utf-8");

    /* 分段发送，避免巨大栈缓冲 */
    httpd_resp_sendstr_chunk(req,
        "<!DOCTYPE html><html><head><meta charset=utf-8>"
        "<meta name=viewport content=\"width=device-width,initial-scale=1\">"
        "<title>ESP32 配网</title>"
        "<style>"
        "body{font-family:sans-serif;max-width:480px;margin:1.5rem auto;padding:0 1rem;}"
        "label{display:block;margin-top:.75rem;font-size:.9rem;color:#333}"
        "input{width:100%;padding:.45rem;box-sizing:border-box}"
        "button{margin-top:1.2rem;padding:.6rem 1.2rem;width:100%}"
        ".box{background:#f4f4f4;padding:.75rem;border-radius:6px;margin-bottom:1rem}"
        "code{font-size:.95rem}"
        "</style></head><body>"
        "<h1>ESP32 配网</h1>"
        "<div class=box>"
        "<div>STA IP（只读）: <code>");
    httpd_resp_sendstr_chunk(req, sta_ip);
    httpd_resp_sendstr_chunk(req, "</code></div><div>AP IP（当前）: <code>");
    httpd_resp_sendstr_chunk(req, ap_ip_now);
    httpd_resp_sendstr_chunk(req, "</code></div><div>TCP 透传口: <code>");
    {
        char portbuf[16];
        snprintf(portbuf, sizeof(portbuf), "%d", cfg.tcp_port);
        httpd_resp_sendstr_chunk(req, portbuf);
    }
    httpd_resp_sendstr_chunk(req,
        "</code>（业务数据走此端口，不经过本页）</div></div>"
        "<form method=POST action=/save>"
        "<label>STA SSID（连路由器）</label>");

    httpd_resp_sendstr_chunk(req, "<input name=sta_ssid value=\"");
    httpd_resp_sendstr_chunk(req, cfg.sta_ssid);
    httpd_resp_sendstr_chunk(req, "\">");

    httpd_resp_sendstr_chunk(req, "<label>STA 密码</label><input name=sta_pass type=password value=\"");
    httpd_resp_sendstr_chunk(req, cfg.sta_pass);
    httpd_resp_sendstr_chunk(req, "\">");

    httpd_resp_sendstr_chunk(req, "<label>AP SSID（板子热点名）</label><input name=ap_ssid value=\"");
    httpd_resp_sendstr_chunk(req, cfg.ap_ssid);
    httpd_resp_sendstr_chunk(req, "\">");

    httpd_resp_sendstr_chunk(req, "<label>AP 密码</label><input name=ap_pass type=password value=\"");
    httpd_resp_sendstr_chunk(req, cfg.ap_pass);
    httpd_resp_sendstr_chunk(req, "\">");

    httpd_resp_sendstr_chunk(req, "<label>AP IP（可改）</label><input name=ap_ip value=\"");
    httpd_resp_sendstr_chunk(req, cfg.ap_ip);
    httpd_resp_sendstr_chunk(req, "\">");

    httpd_resp_sendstr_chunk(req, "<label>AP channel</label><input name=ap_channel type=number min=1 max=13 value=\"");
    {
        char num[16];
        snprintf(num, sizeof(num), "%d", cfg.ap_channel);
        httpd_resp_sendstr_chunk(req, num);
    }
    httpd_resp_sendstr_chunk(req, "\">");

    httpd_resp_sendstr_chunk(req, "<label>TCP port</label><input name=tcp_port type=number min=1 max=65535 value=\"");
    {
        char num[16];
        snprintf(num, sizeof(num), "%d", cfg.tcp_port);
        httpd_resp_sendstr_chunk(req, num);
    }
    httpd_resp_sendstr_chunk(req, "\">");

    httpd_resp_sendstr_chunk(req,
        "<button type=submit>Save & Reboot</button></form>"
        "<p style=\"color:#666;font-size:.85rem\">Connect SoftAP then open this page. "
        "ROS uses STA IP + TCP port. Config via HTTP, not TCP bridge.</p>"
        "</body></html>");
    httpd_resp_sendstr_chunk(req, NULL);
    return ESP_OK;
}

static esp_err_t api_cfg_get_handler(httpd_req_t *req)
{
    conn_cfg_t cfg;
    cfg_load(&cfg);

    char sta_ip[16] = {0};
    fill_netif_ip("WIFI_STA_DEF", sta_ip, sizeof(sta_ip));

    char json[512];
    snprintf(json, sizeof(json),
             "{\"sta_ssid\":\"%s\",\"ap_ssid\":\"%s\",\"ap_ip\":\"%s\","
             "\"ap_channel\":%d,\"tcp_port\":%d,\"sta_ip\":\"%s\"}",
             cfg.sta_ssid, cfg.ap_ssid, cfg.ap_ip,
             cfg.ap_channel, cfg.tcp_port,
             sta_ip[0] ? sta_ip : "");

    httpd_resp_set_type(req, "application/json");
    return httpd_resp_send(req, json, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t save_post_handler(httpd_req_t *req)
{
    if (req->content_len <= 0 || req->content_len > 1024) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "bad body");
        return ESP_FAIL;
    }

    char *body = calloc(1, req->content_len + 1);
    if (body == NULL) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "oom");
        return ESP_FAIL;
    }

    int received = 0;
    while (received < req->content_len) {
        int r = httpd_req_recv(req, body + received, req->content_len - received);
        if (r <= 0) {
            free(body);
            httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "recv fail");
            return ESP_FAIL;
        }
        received += r;
    }

    conn_cfg_t cfg;
    cfg_load(&cfg);

    char tmp[CFG_PASS_MAX];
    if (form_get(body, "sta_ssid", tmp, sizeof(tmp))) {
        strncpy(cfg.sta_ssid, tmp, sizeof(cfg.sta_ssid) - 1);
    }
    if (form_get(body, "sta_pass", tmp, sizeof(tmp))) {
        strncpy(cfg.sta_pass, tmp, sizeof(cfg.sta_pass) - 1);
    }
    if (form_get(body, "ap_ssid", tmp, sizeof(tmp))) {
        strncpy(cfg.ap_ssid, tmp, sizeof(cfg.ap_ssid) - 1);
    }
    if (form_get(body, "ap_pass", tmp, sizeof(tmp))) {
        strncpy(cfg.ap_pass, tmp, sizeof(cfg.ap_pass) - 1);
    }
    if (form_get(body, "ap_ip", tmp, sizeof(tmp))) {
        strncpy(cfg.ap_ip, tmp, sizeof(cfg.ap_ip) - 1);
    }
    if (form_get(body, "ap_channel", tmp, sizeof(tmp))) {
        cfg.ap_channel = atoi(tmp);
    }
    if (form_get(body, "tcp_port", tmp, sizeof(tmp))) {
        cfg.tcp_port = atoi(tmp);
    }
    free(body);

    if (cfg.tcp_port <= 0 || cfg.tcp_port > 65535) {
        cfg.tcp_port = 3333;
    }
    if (cfg.ap_channel < 1 || cfg.ap_channel > 13) {
        cfg.ap_channel = 1;
    }

    esp_err_t err = cfg_save(&cfg);
    if (err != ESP_OK) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "nvs save fail");
        return ESP_FAIL;
    }

    httpd_resp_set_type(req, "text/html; charset=utf-8");
    httpd_resp_sendstr(req,
                       "<!DOCTYPE html><html><body>"
                       "<p>Saved. Rebooting...</p>"
                       "<p>Then connect SoftAP (new AP IP if changed) or check serial for STA got ip.</p>"
                       "</body></html>");

    xTaskCreate(reboot_later, "reboot", 2048, NULL, 5, NULL);
    return ESP_OK;
}

esp_err_t http_cfg_start(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.server_port = 80;
    config.lru_purge_enable = true;

    httpd_handle_t server = NULL;
    esp_err_t err = httpd_start(&server, &config);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "httpd_start: %s", esp_err_to_name(err));
        return err;
    }

    const httpd_uri_t uri_root = {
        .uri = "/",
        .method = HTTP_GET,
        .handler = root_get_handler,
    };
    const httpd_uri_t uri_api = {
        .uri = "/api/cfg",
        .method = HTTP_GET,
        .handler = api_cfg_get_handler,
    };
    const httpd_uri_t uri_save = {
        .uri = "/save",
        .method = HTTP_POST,
        .handler = save_post_handler,
    };

    httpd_register_uri_handler(server, &uri_root);
    httpd_register_uri_handler(server, &uri_api);
    httpd_register_uri_handler(server, &uri_save);

    ESP_LOGI(TAG, "HTTP cfg page on :80  (GET /  GET /api/cfg  POST /save)");
    return ESP_OK;
}
