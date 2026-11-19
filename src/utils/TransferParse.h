// Saitama — TransferParse.h
// Copyright 2026 Saitama — GPL-3.0-or-later
//
// One line of a transfer file (import/export between MeshCore devices):
//
//   identity: <128 hex>                         the 64-byte private key
//   meshcore://contact/add?name=..&public_key=<64 hex>&type=<1..4>
//   meshcore://<hex>                            a whole advert packet, as the
//                                               official apps and meshcore-cli
//                                               export a contact
//   meshcore://channel/add?name=..&secret=<32 hex>
//   # comment, or a blank line
//
// The links are the ones MeshCore apps share as QR codes. Plain C++ with no
// Arduino headers, so it can be tested on a desktop (test/transfer_parse).

#pragma once
#include <stddef.h>
#include <stdint.h>

namespace ops { namespace transfer {

enum class LineKind : uint8_t { Skip, Identity, Contact, Channel, Bad };

struct Line {
    LineKind kind;
    char     name[32];     // contact / channel name (URL-decoded, cut to fit)
    uint8_t  key[64];      // Identity: private key; Contact: public key in [0..31]
    uint8_t  type;         // Contact: MeshCore advert type (1 chat, 2 repeater, 3 room, 4 sensor)
    uint8_t  secret[16];   // Channel: 16-byte secret
    // Contact from an advert packet: what its signature covers, for the
    // caller to check (pub key + timestamp + app data, signed by the key).
    bool     fromAdvert;
    uint8_t  sig[64];
    uint8_t  signedMsg[32 + 4 + 32];
    uint8_t  signedLen;
};

// Longest line parseLine() accepts in full (a hex advert packet with a long
// path); read lines into a buffer at least this big.
static constexpr int LINE_MAX = 600;

// Parses one line (no newline needed; trailing \r and spaces are ignored).
// Unknown or malformed lines come back as Bad, comments and blanks as Skip.
LineKind parseLine(const char* line, Line& out);

// Writers for the export file. Each returns the length written (0 if out is
// too small); out is NUL-terminated.
size_t writeIdentity(char* out, size_t outMax, const uint8_t prv[64]);
size_t writeContact(char* out, size_t outMax, const char* name,
                    const uint8_t pub[32], uint8_t type);
size_t writeChannel(char* out, size_t outMax, const char* name,
                    const uint8_t secret[16]);

}}  // namespace ops::transfer
