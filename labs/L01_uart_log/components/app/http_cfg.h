#ifndef __HTTP_CFG_H__
#define __HTTP_CFG_H__

#include "esp_err.h"

/** 启动 HTTP:80 配网页（与 TCP 透传端口分离） */
esp_err_t http_cfg_start(void);

#endif
