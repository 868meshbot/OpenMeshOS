// Saitama — cardputer/AdvertWindow.h
// Copyright 2026 Saitama — GPL-3.0-or-later
//
// Settings > Advert on boards without the launcher's Advertise app: pick the
// auto-advert interval (ops::autoadvert, /ops/advert_config.json — the same
// file as the T-Deck). openAdvertApp() is the carousel's Advert app: send an
// advert now (zero hop or flood) and set the interval, on its own screen.

#pragma once

namespace ops { namespace ui {

void openAdvertWindow();
void openAdvertApp();

}}  // namespace ops::ui
