#pragma once

#include "esp_lvgl_port.h"

#ifdef __cplusplus
extern "C" {
#endif

// Start the RGB panel and GT911 once. Only the phone UI needs the input handle.
lv_display_t *lcd4_lvgl_start(lv_indev_t **input);

#ifdef __cplusplus
}
#endif
