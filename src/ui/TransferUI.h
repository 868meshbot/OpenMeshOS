// Saitama — TransferUI.h
// Copyright 2026 Saitama — GPL-3.0-or-later
//
// Settings > Backup & Restore > Import / Export: the windows around
// ops::transfer (utils/Transfer.h). Import lists /import/*.txt, shows what a
// file holds and what's new, and applies what's ticked; Export writes the
// contacts, repeaters and channels (and, if ticked, the private key) to
// /export/.

#pragma once

namespace ops { namespace ui {

void openImportPicker();
void openExportDialog();

}}  // namespace ops::ui
