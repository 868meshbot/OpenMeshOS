// Saitama — Transfer.h
// Copyright 2026 Saitama — GPL-3.0-or-later
//
// Import and export between MeshCore devices through a text file on the SD
// card (format: TransferParse.h). Import reads /import/<file>.txt; export
// writes /export/saitama-<name>-<date>.txt. Moving between Saitama devices
// uses the /ops/ backup instead.
//
// Import is two steps: scan() fills a Preview (nothing changes), apply()
// does what the user ticked. An imported identity needs a restart.

#pragma once
#include <stddef.h>
#include <stdint.h>

namespace ops { namespace transfer {

static constexpr const char* IMPORT_DIR = "/import";
static constexpr const char* EXPORT_DIR = "/export";

// Names of the .txt files in /import, NUL-separated in buf. Returns the count.
int listImportFiles(char* buf, size_t bufSize);

struct Preview {
    bool hasIdentity;      // an identity: line (the first valid one counts)
    bool identitySame;     // ...and it's the key this node already has
    int  contacts;         // chat / room / sensor contacts in the file
    int  contactsKnown;    //   of which already saved
    int  repeaters;        // type 2
    int  repeatersKnown;
    int  channels;
    int  channelsKnown;    //   same name and secret already set up
    int  channelsNoRoom;   //   no free channel slot left for them
    int  bad;              // lines that couldn't be read
};

// Reads /import/<name>. False if the file can't be opened.
bool scan(const char* name, Preview& out);

struct Result {
    int  contactsAdded, repeatersAdded, channelsAdded;
    int  skipped;          // full lists, no free slot, bad lines
    bool identityImported; // restart now
    bool identityFailed;   // invalid key or not saved
};

bool apply(const char* name, bool doIdentity, bool doContacts, bool doChannels,
           Result& out);

// Writes contacts and repeaters with a known key and the private channels,
// plus the identity if withKey (unencrypted: the caller warns first). Puts
// the file's path in pathOut. False if the SD card can't be written.
bool exportAll(bool withKey, char* pathOut, size_t pathMax, int* countOut = nullptr);

}}  // namespace ops::transfer
