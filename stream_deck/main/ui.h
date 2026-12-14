#pragma once
#include "lvgl.h"

typedef void (*ui_action_cb_t)(const char *action);

void ui_init(ui_action_cb_t on_action);
void ui_set_status(const char *text);   // call with the LVGL lock held