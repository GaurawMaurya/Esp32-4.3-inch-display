#include "ui.h"
#include "esp_log.h"

static const char *TAG = "ui";
static ui_action_cb_t s_on_action;
static lv_obj_t *s_status;

static void btn_cb(lv_event_t *e)
{
    const char *action = (const char *)lv_event_get_user_data(e);
    ESP_LOGI(TAG, "pressed: %s", action);
    if (s_on_action) s_on_action(action);
}

static void make_btn(lv_obj_t *parent, const char *symbol, const char *text,
                     const char *action, lv_color_t color)
{
    lv_obj_t *b = lv_btn_create(parent);
    lv_obj_set_size(b, 220, 220);
    lv_obj_set_style_radius(b, 24, 0);
    lv_obj_set_style_bg_color(b, color, 0);
    lv_obj_set_style_bg_color(b, lv_color_darken(color, LV_OPA_30), LV_STATE_PRESSED);
    lv_obj_add_event_cb(b, btn_cb, LV_EVENT_CLICKED, (void *)action);

    lv_obj_set_flex_flow(b, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(b, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *icon = lv_label_create(b);
    lv_label_set_text(icon, symbol);
    lv_obj_set_style_text_font(icon, &lv_font_montserrat_28, 0);

    lv_obj_t *lbl = lv_label_create(b);
    lv_label_set_text(lbl, text);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_28, 0);
}

void ui_init(ui_action_cb_t on_action)
{
    s_on_action = on_action;

    lv_obj_t *scr = lv_scr_act();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x101418), 0);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);   // v8 name

    /* Row of buttons */
    lv_obj_t *row = lv_obj_create(scr);
    lv_obj_set_size(row, 800, 400);
    lv_obj_align(row, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_opa(row, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(row, 0, 0);
    lv_obj_clear_flag(row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_SPACE_EVENLY,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    make_btn(row, LV_SYMBOL_AUDIO, "Spotify", "spotify", lv_color_hex(0x1DB954));
    make_btn(row, LV_SYMBOL_HOME,  "Chrome",  "chrome",  lv_color_hex(0x4285F4));
    make_btn(row, LV_SYMBOL_PLAY,  "Steam",   "steam",   lv_color_hex(0x2A475E));

    /* Status bar */
    s_status = lv_label_create(scr);
    lv_label_set_text(s_status, "Ready");
    lv_obj_set_style_text_color(s_status, lv_color_white(), 0);
    lv_obj_align(s_status, LV_ALIGN_BOTTOM_MID, 0, -15);
}

void ui_set_status(const char *text)
{
    if (s_status) lv_label_set_text(s_status, text);
}