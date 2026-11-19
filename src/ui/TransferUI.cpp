// Saitama — TransferUI.cpp
// Copyright 2026 Saitama — GPL-3.0-or-later
//
//  ┌──────────── Import ───────────────── ✕ ┐   ┌──────── Import ─────── ✕ ┐
//  │ Files in /import on the SD card:       │   │ bob-tdeck.txt            │
//  │ [ bob-tdeck.txt                      ] │ → │ Identity: replaces yours │
//  │ [ hikers.txt                         ] │   │ Contacts 23 (4 saved)    │
//  └────────────────────────────────────────┘   │ [x] Identity [x] Contacts│
//                                               │ [ Import ]  [ Cancel ]   │
//                                               └──────────────────────────┘
// One full-screen window at a time. Windows are only ever deleted with
// lv_obj_del_async(): the button that opens the next one lives inside it.

#include "TransferUI.h"
#include "Theme.h"
#include "../features.h"
#include "../utils/Transfer.h"
#include "../utils/SDCard.h"
#include "../utils/Log.h"
#include <Arduino.h>
#include <lvgl.h>
#include <stdio.h>
#include <string.h>

namespace ops { namespace ui {

static lv_obj_t* s_win = nullptr;
static char      s_file[64];                 // file picked in /import
static lv_obj_t* s_cbId = nullptr, *s_cbContacts = nullptr, *s_cbChannels = nullptr;
static lv_obj_t* s_cbKey = nullptr;          // export: include private key
static lv_obj_t* s_status = nullptr;
static bool      s_restartPending = false;

static void _close()
{
    if (s_win) lv_obj_del_async(s_win);
    s_win = nullptr;
    s_cbId = s_cbContacts = s_cbChannels = s_cbKey = s_status = nullptr;
}

static void _onClose(lv_event_t* /*e*/) { _close(); }

static void _onKey(lv_event_t* e)
{
    if (lv_event_get_key(e) == LV_KEY_ESC) _close();
}

// Full-screen window with a title bar (title, ✕) and a column body.
static lv_obj_t* _window(const char* title)
{
    // The old window may hold the button that got us here: delete it later,
    // never from inside its own event.
    if (s_win) { lv_obj_del_async(s_win); s_win = nullptr; }
    s_win = lv_obj_create(lv_scr_act());
    lv_obj_set_size(s_win, OPS_SCREEN_W, OPS_SCREEN_H);
    lv_obj_set_pos(s_win, 0, 0);
    lv_obj_set_style_bg_color(s_win, theme::BG, 0);
    lv_obj_set_style_bg_opa(s_win, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_win, 0, 0);
    lv_obj_set_style_radius(s_win, 0, 0);
    lv_obj_set_style_pad_all(s_win, 6, 0);
    lv_obj_set_style_pad_row(s_win, 5, 0);
    lv_obj_set_flex_flow(s_win, LV_FLEX_FLOW_COLUMN);
    lv_obj_add_event_cb(s_win, _onKey, LV_EVENT_KEY, nullptr);

    lv_obj_t* bar = lv_obj_create(s_win);
    lv_obj_set_size(bar, lv_pct(100), 22);
    lv_obj_set_style_bg_opa(bar, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(bar, 0, 0);
    lv_obj_set_style_pad_all(bar, 0, 0);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t* t = lv_label_create(bar);
    lv_label_set_text(t, title);
    lv_obj_set_style_text_color(t, theme::ACCENT, 0);
    lv_obj_set_style_text_font(t, &lv_font_montserrat_14, 0);
    lv_obj_align(t, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t* x = lv_btn_create(bar);
    lv_obj_set_size(x, 32, 22);
    lv_obj_align(x, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_bg_color(x, theme::BG_CARD, 0);
    lv_obj_set_style_shadow_width(x, 0, 0);
    lv_obj_add_event_cb(x, _onClose, LV_EVENT_CLICKED, nullptr);
    lv_obj_t* xl = lv_label_create(x);
    lv_label_set_text(xl, LV_SYMBOL_CLOSE);
    lv_obj_center(xl);
    return s_win;
}

static lv_obj_t* _text(lv_obj_t* parent, const char* txt, lv_color_t col)
{
    lv_obj_t* l = lv_label_create(parent);
    lv_label_set_text(l, txt);
    lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(l, lv_pct(100));
    lv_obj_set_style_text_color(l, col, 0);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0);
    return l;
}

static lv_obj_t* _button(lv_obj_t* parent, const char* txt, lv_color_t bg,
                         lv_event_cb_t cb, void* ud, lv_coord_t w)
{
    lv_obj_t* b = lv_btn_create(parent);
    lv_obj_set_size(b, w, 26);
    lv_obj_set_style_bg_color(b, bg, 0);
    lv_obj_set_style_radius(b, 4, 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, ud);
    lv_obj_t* l = lv_label_create(b);
    lv_label_set_text(l, txt);
    lv_label_set_long_mode(l, LV_LABEL_LONG_DOT);
    lv_obj_set_style_max_width(l, w - 8, 0);
    lv_obj_set_style_text_color(l, theme::TEXT, 0);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_12, 0);
    lv_obj_center(l);
    return b;
}

static lv_obj_t* _row(lv_obj_t* parent)
{
    lv_obj_t* r = lv_obj_create(parent);
    lv_obj_set_size(r, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(r, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(r, 0, 0);
    lv_obj_set_style_pad_all(r, 0, 0);
    lv_obj_set_style_pad_column(r, 6, 0);
    lv_obj_clear_flag(r, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_flex_flow(r, LV_FLEX_FLOW_ROW_WRAP);
    return r;
}

static lv_obj_t* _check(lv_obj_t* parent, const char* txt, bool on, bool enabled)
{
    lv_obj_t* cb = lv_checkbox_create(parent);
    lv_checkbox_set_text(cb, txt);
    lv_obj_set_style_text_color(cb, enabled ? theme::TEXT : theme::TEXT_MUTED, 0);
    lv_obj_set_style_text_font(cb, &lv_font_montserrat_12, 0);
    if (on && enabled) lv_obj_add_state(cb, LV_STATE_CHECKED);
    if (!enabled) lv_obj_add_state(cb, LV_STATE_DISABLED);
    return cb;
}

static bool _checked(lv_obj_t* cb)
{
    return cb && lv_obj_has_state(cb, LV_STATE_CHECKED) && !lv_obj_has_state(cb, LV_STATE_DISABLED);
}

// ── Import ───────────────────────────────────────────────────────────

static void _restartTimer(lv_timer_t* /*t*/)
{
    ESP.restart();
}

static void _onDoImport(lv_event_t* /*e*/)
{
    bool id = _checked(s_cbId), ct = _checked(s_cbContacts), ch = _checked(s_cbChannels);
    if (!id && !ct && !ch) {
        if (s_status) lv_label_set_text(s_status, "Nothing ticked.");
        return;
    }
    transfer::Result r;
    char msg[160];
    if (!transfer::apply(s_file, id, ct, ch, r)) {
        snprintf(msg, sizeof(msg), LV_SYMBOL_WARNING " Couldn't read %s.", s_file);
    } else {
        int n = snprintf(msg, sizeof(msg), LV_SYMBOL_OK " Added %d contacts, %d repeaters, %d channels.",
                         r.contactsAdded, r.repeatersAdded, r.channelsAdded);
        if (r.skipped && n > 0 && n < (int)sizeof(msg))
            n += snprintf(msg + n, sizeof(msg) - n, " %d skipped.", r.skipped);
        if (r.identityFailed && n > 0 && n < (int)sizeof(msg))
            snprintf(msg + n, sizeof(msg) - n, "\nIdentity NOT imported: the key is invalid or couldn't be saved.");
        else if (r.identityImported && n > 0 && n < (int)sizeof(msg))
            snprintf(msg + n, sizeof(msg) - n, "\nIdentity imported: restarting...");
    }
    if (s_status) {
        lv_label_set_text(s_status, msg);
        lv_obj_scroll_to_view(s_status, LV_ANIM_OFF);
    }
    if (r.identityImported && !s_restartPending) {
        s_restartPending = true;
        lv_timer_t* t = lv_timer_create(_restartTimer, 2500, nullptr);
        lv_timer_set_repeat_count(t, 1);
    }
}

static void _openPreview()
{
    transfer::Preview p;
    if (!transfer::scan(s_file, p)) {
        lv_obj_t* w = _window("Import");
        char m[120];
        snprintf(m, sizeof(m), LV_SYMBOL_WARNING " Couldn't read /import/%s.", s_file);
        _text(w, m, theme::ORANGE);
        return;
    }
    lv_obj_t* w = _window("Import");
    _text(w, s_file, theme::TEXT_MUTED);

    char buf[120];
    if (p.hasIdentity)
        _text(w, p.identitySame ? "Identity: the same as this node's."
                                : "Identity: REPLACES this node's identity. People who "
                                  "saved your old key won't reach you.",
              p.identitySame ? theme::TEXT_MUTED : theme::ORANGE);
    snprintf(buf, sizeof(buf), "Contacts: %d (%d already saved)\nRepeaters: %d (%d already saved)",
             p.contacts, p.contactsKnown, p.repeaters, p.repeatersKnown);
    _text(w, buf, theme::TEXT);
    int n = snprintf(buf, sizeof(buf), "Channels: %d (%d already set up)",
                     p.channels, p.channelsKnown);
    if (p.channelsNoRoom && n > 0)
        snprintf(buf + n, sizeof(buf) - n, ", %d won't fit (9 max)", p.channelsNoRoom);
    _text(w, buf, theme::TEXT);
    if (p.bad) {
        snprintf(buf, sizeof(buf), "%d line(s) couldn't be read and will be skipped.", p.bad);
        _text(w, buf, theme::TEXT_MUTED);
    }

    lv_obj_t* checks = _row(w);
    bool newId = p.hasIdentity && !p.identitySame;
    // The identity is never ticked for you: replacing it is a big step.
    s_cbId       = _check(checks, "Identity", false, newId);
    s_cbContacts = _check(checks, "Contacts", true, p.contacts + p.repeaters > 0);
    s_cbChannels = _check(checks, "Channels", true, p.channels > p.channelsKnown);

    lv_obj_t* btns = _row(w);
    lv_coord_t bw = (OPS_SCREEN_W - 12 - 6) / 2;
    _button(btns, LV_SYMBOL_DOWNLOAD " Import", theme::PRIMARY, _onDoImport, nullptr, bw);
    _button(btns, "Cancel", theme::BG_CARD, _onClose, nullptr, bw);
    s_status = _text(w, "", theme::GREEN);
}

static void _onPickFile(lv_event_t* e)
{
    lv_obj_t* btn = lv_event_get_target(e);
    lv_obj_t* l = lv_obj_get_child(btn, 0);
    snprintf(s_file, sizeof(s_file), "%s", l ? lv_label_get_text(l) : "");
    _openPreview();   // replaces this window
}

void openImportPicker()
{
    lv_obj_t* w = _window("Import");
    if (!sdcard::isMounted() && !sdcard::tryMount()) {
        _text(w, LV_SYMBOL_WARNING " No SD card.", theme::ORANGE);
        return;
    }
    static char names[512];
    int n = transfer::listImportFiles(names, sizeof(names));
    if (n == 0) {
        _text(w, "No files to import.\n\nPut a .txt file in /import on the SD card. "
                 "Each line is one of:\n"
                 "identity: <128 hex>\n"
                 "meshcore://contact/add?...\n"
                 "meshcore://<hex advert>\n"
                 "meshcore://channel/add?...", theme::TEXT_MUTED);
        return;
    }
    _text(w, "Files in /import on the SD card:", theme::TEXT_MUTED);
    const char* p = names;
    for (int i = 0; i < n; i++, p += strlen(p) + 1)
        _button(w, p, theme::BG_CARD, _onPickFile, nullptr, OPS_SCREEN_W - 12);
}

// ── Export ───────────────────────────────────────────────────────────

static void _onKeyTick(lv_event_t* /*e*/)
{
    if (!s_status) return;
    lv_label_set_text(s_status, _checked(s_cbKey)
        ? LV_SYMBOL_WARNING " The private key is written UNENCRYPTED. Anyone "
          "with the file can act as this node. Delete it once it's imported."
        : "");
    lv_obj_set_style_text_color(s_status, theme::ORANGE, 0);
}

static void _onDoExport(lv_event_t* /*e*/)
{
    char path[96];
    int count = 0;
    bool ok = transfer::exportAll(_checked(s_cbKey), path, sizeof(path), &count);
    char msg[160];
    if (ok) snprintf(msg, sizeof(msg), LV_SYMBOL_OK " Wrote %d entries to\n%s", count, path);
    else    snprintf(msg, sizeof(msg), LV_SYMBOL_WARNING " Couldn't write to the SD card.");
    if (s_status) {
        lv_label_set_text(s_status, msg);
        lv_obj_set_style_text_color(s_status, ok ? theme::GREEN : theme::ORANGE, 0);
        lv_obj_scroll_to_view(s_status, LV_ANIM_OFF);
    }
}

void openExportDialog()
{
    lv_obj_t* w = _window("Export");
    if (!sdcard::isMounted() && !sdcard::tryMount()) {
        _text(w, LV_SYMBOL_WARNING " No SD card.", theme::ORANGE);
        return;
    }
    _text(w, "Writes your contacts, repeaters and channels to /export on the SD "
             "card, as meshcore:// links other devices can import.", theme::TEXT_MUTED);
    s_cbKey = _check(w, "Include my private key", false, true);
    lv_obj_add_event_cb(s_cbKey, _onKeyTick, LV_EVENT_VALUE_CHANGED, nullptr);
    lv_obj_t* btns = _row(w);
    lv_coord_t bw = (OPS_SCREEN_W - 12 - 6) / 2;
    _button(btns, LV_SYMBOL_UPLOAD " Export", theme::PRIMARY, _onDoExport, nullptr, bw);
    _button(btns, "Close", theme::BG_CARD, _onClose, nullptr, bw);
    s_status = _text(w, "", theme::GREEN);
}

}}  // namespace ops::ui
