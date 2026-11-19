// Saitama — cardputer/AdvertWindow.cpp
// Copyright 2026 Saitama — GPL-3.0-or-later

#include "AdvertWindow.h"
#include "../Theme.h"
#include "../ScreenSettings.h"
#include "../ScreenLauncher.h"
#include "../../mesh/MeshService.h"
#include "../../utils/Config.h"
#include "../../utils/AutoAdvert.h"
#include "../../utils/Log.h"
#include <lvgl.h>
#include <stdio.h>
#include <time.h>

namespace ops { namespace ui {

// One button per auto-advert interval: Enter picks it and closes. No status
// lines, timer or drop-down — just the setting (adverts can still be sent by
// hand with the Terminal "advert" command).

static lv_obj_t* s_modal = nullptr;

static const char* const kLabels[autoadvert::NUM_CHOICES] = {
    "Off", "Every 3 hours", "Every 6 hours", "Every 12 hours", "Every 24 hours"
};

static void _close()
{
    if (s_modal) lv_obj_del_async(s_modal);   // runs from its own button / key
    s_modal = nullptr;
    ScreenSettings::show();   // refresh the Advert row's value
}

static void _onPick(lv_event_t* e)
{
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    if (!autoadvert::setChoice(idx))
        OPS_LOG("Advert", "auto advert setting not saved (SD?)");
    _close();
}

static void _onKey(lv_event_t* e)
{
    if (lv_event_get_key(e) == LV_KEY_ESC) _close();
}

void openAdvertWindow()
{
    if (s_modal) return;
    const int cur = autoadvert::choice();

    // 135 px: title 16 + 5 buttons x 18 + gaps = about 120 px.
    s_modal = lv_obj_create(lv_scr_act());
    lv_obj_set_size(s_modal, OPS_SCREEN_W, OPS_SCREEN_H);
    lv_obj_set_pos(s_modal, 0, 0);
    lv_obj_set_style_bg_color(s_modal, theme::BG, 0);
    lv_obj_set_style_bg_opa(s_modal, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_modal, 0, 0);
    lv_obj_set_style_radius(s_modal, 0, 0);
    lv_obj_set_style_pad_all(s_modal, 4, 0);
    lv_obj_set_style_pad_row(s_modal, 3, 0);
    lv_obj_set_flex_flow(s_modal, LV_FLEX_FLOW_COLUMN);
    lv_obj_clear_flag(s_modal, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(s_modal, _onKey, LV_EVENT_KEY, nullptr);

    lv_obj_t* title = lv_label_create(s_modal);
    lv_label_set_text(title, LV_SYMBOL_UPLOAD " Auto advert");
    lv_obj_set_style_text_color(title, theme::ACCENT, 0);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_12, 0);

    lv_group_t* g = lv_group_get_default();
    lv_obj_t* focus = nullptr;
    for (int i = 0; i < autoadvert::NUM_CHOICES; i++) {
        bool on = (i == cur);
        lv_obj_t* b = lv_btn_create(s_modal);
        lv_obj_set_size(b, lv_pct(100), 18);
        lv_obj_set_style_bg_color(b, on ? theme::PRIMARY : theme::BG_CARD, 0);
        lv_obj_set_style_border_color(b, on ? theme::ACCENT : theme::BORDER, 0);
        lv_obj_set_style_border_width(b, 1, 0);
        lv_obj_set_style_radius(b, 4, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_set_style_pad_all(b, 0, 0);
        lv_obj_add_event_cb(b, _onPick, LV_EVENT_CLICKED, (void*)(intptr_t)i);
        lv_obj_add_event_cb(b, _onKey, LV_EVENT_KEY, nullptr);
        lv_obj_t* l = lv_label_create(b);
        lv_label_set_text(l, kLabels[i]);
        lv_obj_set_style_text_color(l, on ? theme::TEXT : theme::TEXT_MUTED, 0);
        lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0);
        lv_obj_center(l);
        if (g) lv_group_add_obj(g, b);
        if (on) focus = b;
    }
    if (g && focus) lv_group_focus_obj(focus);
}

// ── Advert app (carousel) ────────────────────────────────────────────
// Its own screen, so the launcher doesn't take the keys:
//
//  ┌──────────────────────────────────────┐
//  │ ⇧ Advert                             │
//  │ [      Send advert (zero hop)      ] │
//  │ [        Send advert (flood)       ] │
//  │ [     Auto: Every 6 hours  ◂▸      ] │  Enter cycles the interval
//  │ Sent 14:32 (flood)                   │
//  │ Location ON (GPS)                    │
//  └──────────────────────────────────────┘

static lv_obj_t* s_appScr   = nullptr;
static lv_obj_t* s_autoLbl  = nullptr;
static lv_obj_t* s_sentLbl  = nullptr;

static void _appClose()
{
    if (!s_appScr) return;
    lv_obj_t* scr = s_appScr;
    s_appScr = nullptr;
    s_autoLbl = s_sentLbl = nullptr;
    ScreenLauncher::show();
    lv_obj_del_async(scr);   // runs from one of its own key handlers
}

static void _appOnKey(lv_event_t* e)
{
    if (lv_event_get_key(e) == LV_KEY_ESC) _appClose();
}

static void _appShowAuto()
{
    if (!s_autoLbl) return;
    char buf[40];
    snprintf(buf, sizeof(buf), "Auto: %s", kLabels[autoadvert::choice()]);
    lv_label_set_text(s_autoLbl, buf);
}

static void _appOnSend(lv_event_t* e)
{
    bool flood = (bool)(intptr_t)lv_event_get_user_data(e);
    bool ok = MeshService::instance().sendAdvert(0, flood);
    if (!s_sentLbl) return;
    char buf[48];
    time_t now = config::localEpoch();
    if (!ok) {
        snprintf(buf, sizeof(buf), LV_SYMBOL_WARNING " Not sent");
    } else if (now >= 1700000000) {
        struct tm t;
        gmtime_r(&now, &t);
        snprintf(buf, sizeof(buf), "Sent %02d:%02d (%s)", t.tm_hour, t.tm_min,
                 flood ? "flood" : "zero hop");
    } else {
        snprintf(buf, sizeof(buf), "Sent (%s)", flood ? "flood" : "zero hop");
    }
    lv_label_set_text(s_sentLbl, buf);
    lv_obj_set_style_text_color(s_sentLbl, ok ? theme::GREEN : theme::RED, 0);
}

static void _appOnAuto(lv_event_t* /*e*/)
{
    int next = (autoadvert::choice() + 1) % autoadvert::NUM_CHOICES;
    if (!autoadvert::setChoice(next))
        OPS_LOG("Advert", "auto advert setting not saved (SD?)");
    _appShowAuto();
}

static lv_obj_t* _appBtn(lv_obj_t* parent, const char* text, lv_event_cb_t cb, void* ud)
{
    lv_obj_t* b = lv_btn_create(parent);
    lv_obj_set_size(b, lv_pct(100), 22);
    lv_obj_set_style_bg_color(b, theme::BG_CARD, 0);
    lv_obj_set_style_border_color(b, theme::BORDER, 0);
    lv_obj_set_style_border_width(b, 1, 0);
    lv_obj_set_style_border_color(b, theme::ACCENT, LV_STATE_FOCUSED);
    lv_obj_set_style_bg_color(b, theme::PRIMARY, LV_STATE_FOCUSED);
    lv_obj_set_style_radius(b, 4, 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_pad_all(b, 0, 0);
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, ud);
    lv_obj_add_event_cb(b, _appOnKey, LV_EVENT_KEY, nullptr);
    lv_obj_t* l = lv_label_create(b);
    lv_label_set_text(l, text);
    lv_obj_set_style_text_color(l, theme::TEXT, 0);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0);
    lv_obj_center(l);
    lv_group_t* g = lv_group_get_default();
    if (g) lv_group_add_obj(g, b);
    return l;
}

void openAdvertApp()
{
    if (s_appScr) { lv_scr_load(s_appScr); return; }

    s_appScr = lv_obj_create(nullptr);
    lv_obj_set_size(s_appScr, OPS_SCREEN_W, OPS_SCREEN_H);
    lv_obj_set_style_bg_color(s_appScr, theme::BG, 0);
    lv_obj_set_style_pad_all(s_appScr, 4, 0);
    lv_obj_set_style_pad_row(s_appScr, 4, 0);
    lv_obj_set_flex_flow(s_appScr, LV_FLEX_FLOW_COLUMN);
    lv_obj_clear_flag(s_appScr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(s_appScr, _appOnKey, LV_EVENT_KEY, nullptr);

    lv_obj_t* title = lv_label_create(s_appScr);
    lv_label_set_text(title, LV_SYMBOL_UPLOAD " Advert");
    lv_obj_set_style_text_color(title, theme::ACCENT, 0);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_12, 0);

    lv_group_t* g = lv_group_get_default();
    lv_obj_t* first = _appBtn(s_appScr, "Send advert (zero hop)", _appOnSend, (void*)(intptr_t)0);
    _appBtn(s_appScr, "Send advert (flood)", _appOnSend, (void*)(intptr_t)1);
    s_autoLbl = _appBtn(s_appScr, "", _appOnAuto, nullptr);
    _appShowAuto();

    s_sentLbl = lv_label_create(s_appScr);
    lv_label_set_text(s_sentLbl, "Zero hop: nearby only. Flood: whole mesh.");
    lv_obj_set_style_text_color(s_sentLbl, theme::TEXT_MUTED, 0);
    lv_obj_set_style_text_font(s_sentLbl, &lv_font_montserrat_10, 0);

    const auto& cfg = config::get();
    lv_obj_t* loc = lv_label_create(s_appScr);
    lv_label_set_text(loc, cfg.locationSharing ? LV_SYMBOL_GPS " Location shared"
                                               : LV_SYMBOL_GPS " Location not shared");
    lv_obj_set_style_text_color(loc, cfg.locationSharing ? theme::GREEN : theme::TEXT_MUTED, 0);
    lv_obj_set_style_text_font(loc, &lv_font_montserrat_10, 0);

    lv_scr_load(s_appScr);
    if (g && first) lv_group_focus_obj(lv_obj_get_parent(first));
}

}}  // namespace ops::ui
