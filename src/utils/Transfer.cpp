// Saitama — Transfer.cpp
// Copyright 2026 Saitama — GPL-3.0-or-later

#include "Transfer.h"
#include "TransferParse.h"
#include "Config.h"
#include "Contacts.h"
#include "Repeaters.h"
#include "SDCard.h"
#include "Log.h"
#include "../mesh/MeshService.h"
#include <Identity.h>
#include <SD.h>
#include <string.h>
#include <time.h>

namespace ops { namespace transfer {


// ── Helpers ──────────────────────────────────────────────────────────

static bool _validName(const char* n)
{
    size_t l = strlen(n);
    if (l < 5 || l > 60 || n[0] == '.' || strchr(n, '/')) return false;
    return strcasecmp(n + l - 4, ".txt") == 0;
}

static void _importPath(const char* name, char* out, size_t outMax)
{
    snprintf(out, outMax, "%s/%s", IMPORT_DIR, name);
}

// Reads the next line (without the newline) into buf. False at end of file.
static bool _readLine(File& f, char* buf, int bufSize)
{
    if (!f.available()) return false;
    int n = 0;
    while (f.available()) {
        int c = f.read();
        if (c < 0 || c == '\n') break;
        if (n < bufSize - 1) buf[n++] = (char)c;
    }
    buf[n] = '\0';
    return true;
}

static bool _isZero(const uint8_t* b, int n)
{
    for (int i = 0; i < n; i++) if (b[i]) return false;
    return true;
}

static int _b64val(char c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+' || c == '-') return 62;
    if (c == '/' || c == '_') return 63;
    return -1;
}

// Base64 → bytes; returns the byte count (stops at '=' or a bad character).
static int _b64decode(const char* in, uint8_t* out, int outMax)
{
    uint32_t acc = 0; int bits = 0, n = 0;
    for (; *in && *in != '='; in++) {
        int v = _b64val(*in);
        if (v < 0) break;
        acc = (acc << 6) | (uint32_t)v; bits += 6;
        if (bits >= 8) {
            bits -= 8;
            if (n < outMax) out[n] = (uint8_t)(acc >> bits);
            n++;
        }
    }
    return n;
}

// The 16-byte secret channel slot i uses. False if the slot is empty or uses
// a 32-byte key (the transfer format carries 16).
static bool _slotSecret(int i, uint8_t out[16])
{
    const auto& cfg = config::get();
    if (i != 0 && !cfg.channels[i].name[0]) return false;
    char b64[48] = {};
    MeshService::effectiveChannelPsk(i, b64, sizeof(b64));
    uint8_t buf[32];
    if (_b64decode(b64, buf, sizeof(buf)) != 16) return false;
    memcpy(out, buf, 16);
    return true;
}

static const char* _slotName(int i)
{
    const auto& cfg = config::get();
    return cfg.channels[i].name[0] ? cfg.channels[i].name : (i == 0 ? "Public" : "");
}

// Channel already set up: same name (ignoring case and a leading '#') and secret.
static bool _channelKnown(const Line& l)
{
    const char* a = l.name[0] == '#' ? l.name + 1 : l.name;
    for (int i = 0; i < 10; i++) {
        uint8_t s[16];
        if (!_slotSecret(i, s) || memcmp(s, l.secret, 16) != 0) continue;
        const char* n = _slotName(i);
        if (n[0] == '#') n++;
        if (strcasecmp(n, a) == 0) return true;
    }
    return false;
}

static int _freeChannelSlot()
{
    const auto& cfg = config::get();
    for (int i = 1; i < 10; i++)
        if (!cfg.channels[i].name[0]) return i;
    return -1;
}

static int _freeChannelSlots()
{
    const auto& cfg = config::get();
    int n = 0;
    for (int i = 1; i < 10; i++) if (!cfg.channels[i].name[0]) n++;
    return n;
}

// A contact taken from an advert packet must carry a valid signature.
static bool _signatureOk(const Line& l)
{
    if (!l.fromAdvert) return true;
    mesh::Identity id(l.key);
    return id.verify(l.sig, l.signedMsg, l.signedLen);
}

static bool _isSelf(const uint8_t pub[32])
{
    uint8_t self[32];
    MeshService::instance().getSelfPubKey(self);
    return memcmp(self, pub, 32) == 0;
}

// ── List / scan ──────────────────────────────────────────────────────

int listImportFiles(char* buf, size_t bufSize)
{
    if (!buf || bufSize < 2 || !sdcard::isMounted()) return 0;
    File dir = SD.open(IMPORT_DIR);
    if (!dir || !dir.isDirectory()) return 0;
    size_t o = 0;
    int count = 0;
    for (File f = dir.openNextFile(); f; f = dir.openNextFile()) {
        const char* n = f.name();
        const char* slash = strrchr(n, '/');
        if (slash) n = slash + 1;
        bool ok = !f.isDirectory() && _validName(n);
        f.close();
        if (!ok) continue;
        size_t l = strlen(n);
        if (o + l + 2 > bufSize) break;
        memcpy(buf + o, n, l + 1);
        o += l + 1;
        count++;
    }
    buf[o] = '\0';
    dir.close();
    return count;
}

bool scan(const char* name, Preview& out)
{
    memset(&out, 0, sizeof(out));
    if (!name || !_validName(name) || !sdcard::isMounted()) return false;
    char path[80];
    _importPath(name, path, sizeof(path));
    File f = SD.open(path, FILE_READ);
    if (!f) return false;

    int newChannels = 0;
    char line[LINE_MAX];
    Line l;
    while (_readLine(f, line, sizeof(line))) {
        switch (parseLine(line, l)) {
        case LineKind::Identity:
            if (!out.hasIdentity) {
                out.hasIdentity = true;
                uint8_t prv[64];
                MeshService::instance().getSelfPrvKey(prv);
                out.identitySame = memcmp(prv, l.key, 64) == 0;
            }
            break;
        case LineKind::Contact:
            if (_isSelf(l.key)) break;
            if (!_signatureOk(l)) { out.bad++; break; }
            if (l.type == 2) {
                out.repeaters++;
                if (repeaters::findByKey(l.key)) out.repeatersKnown++;
            } else {
                out.contacts++;
                if (contacts::findByKey(l.key)) out.contactsKnown++;
            }
            break;
        case LineKind::Channel:
            out.channels++;
            if (_channelKnown(l)) out.channelsKnown++;
            else                  newChannels++;
            break;
        case LineKind::Bad:
            out.bad++;
            break;
        case LineKind::Skip:
            break;
        }
    }
    f.close();
    int room = _freeChannelSlots();
    if (newChannels > room) out.channelsNoRoom = newChannels - room;
    return true;
}

// ── Apply ────────────────────────────────────────────────────────────

static bool _addContact(const Line& l)
{
    int idx;
    if (contacts::findByKey(l.key, &idx)) {
        contacts::setFullKey(idx, l.key);   // no-op if already known
        return false;
    }
    if (contacts::count() >= contacts::CAPACITY) return false;
    Contact c;
    memset(&c, 0, sizeof(c));
    snprintf(c.name, sizeof(c.name), "%s", l.name[0] ? l.name : "Imported");
    memcpy(c.pubKeyPrefix, l.key, 4);
    memcpy(c.pubKey, l.key, 32);
    c.outPathLen = 0xFF;
    contacts::add(c);
    MeshService::instance().preloadContact(l.key, c.name);
    return true;
}

static bool _addRepeater(const Line& l)
{
    if (repeaters::findByKey(l.key)) return false;
    if (repeaters::count() >= repeaters::CAPACITY) return false;
    Repeater r;
    memset(&r, 0, sizeof(r));
    snprintf(r.name, sizeof(r.name), "%s", l.name[0] ? l.name : "Imported");
    memcpy(r.pubKeyPrefix, l.key, 4);
    memcpy(r.pubKey, l.key, 32);
    r.outPathLen = 0xFF;
    repeaters::add(r);
    MeshService::instance().preloadContact(l.key, r.name);
    return true;
}

static bool _addChannel(const Line& l)
{
    if (_channelKnown(l)) return false;
    int slot = _freeChannelSlot();
    if (slot < 0) return false;
    char hex[33];
    static const char kH[] = "0123456789abcdef";
    for (int i = 0; i < 16; i++) {
        hex[i * 2]     = kH[l.secret[i] >> 4];
        hex[i * 2 + 1] = kH[l.secret[i] & 15];
    }
    hex[32] = '\0';
    char b64[28] = {};
    MeshService::normalizePsk(hex, b64, sizeof(b64));
    config::setChannel(slot, l.name, b64, "");
    MeshService::instance().syncChannel(slot);
    return true;
}

bool apply(const char* name, bool doIdentity, bool doContacts, bool doChannels, Result& out)
{
    memset(&out, 0, sizeof(out));
    if (!name || !_validName(name) || !sdcard::isMounted()) return false;
    char path[80];
    _importPath(name, path, sizeof(path));
    File f = SD.open(path, FILE_READ);
    if (!f) return false;

    contacts::beginBatch();
    repeaters::beginBatch();
    bool idDone = false;
    char line[LINE_MAX];
    Line l;
    while (_readLine(f, line, sizeof(line))) {
        switch (parseLine(line, l)) {
        case LineKind::Identity:
            if (!doIdentity || idDone) break;
            idDone = true;
            if (MeshService::instance().importIdentity(l.key)) out.identityImported = true;
            else                                               out.identityFailed   = true;
            break;
        case LineKind::Contact:
            if (!doContacts || _isSelf(l.key)) break;
            if (!_signatureOk(l)) { out.skipped++; break; }
            if (l.type == 2) { if (_addRepeater(l)) out.repeatersAdded++; }
            else             { if (_addContact(l))  out.contactsAdded++;  }
            break;
        case LineKind::Channel:
            if (!doChannels) break;
            if (_addChannel(l)) out.channelsAdded++;
            break;
        case LineKind::Bad:
            out.skipped++;
            break;
        case LineKind::Skip:
            break;
        }
    }
    f.close();
    repeaters::endBatch();
    contacts::endBatch();
    OPS_LOG("Transfer", "Imported %s: %d contacts, %d repeaters, %d channels%s",
            name, out.contactsAdded, out.repeatersAdded, out.channelsAdded,
            out.identityImported ? ", identity" : "");
    return true;
}

// ── Export ───────────────────────────────────────────────────────────

static bool _writeLine(File& f, const char* s)
{
    size_t l = strlen(s);
    return f.write((const uint8_t*)s, l) == l && f.write((const uint8_t*)"\n", 1) == 1;
}

bool exportAll(bool withKey, char* pathOut, size_t pathMax, int* countOut)
{
    if (countOut) *countOut = 0;
    if (!sdcard::isMounted()) return false;
    if (!SD.exists(EXPORT_DIR)) SD.mkdir(EXPORT_DIR);

    // saitama-<name>-<yyyymmdd-hhmm>.txt; name cut to letters, digits, - and _
    char nm[17] = {};
    const char* cs = config::get().callsign;
    int j = 0;
    for (int i = 0; cs[i] && j < 16; i++) {
        char c = cs[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_')
            nm[j++] = c;
    }
    if (!j) snprintf(nm, sizeof(nm), "node");
    char stamp[20];
    time_t now = config::localEpoch();
    if (now >= 1700000000) {
        struct tm t;
        gmtime_r(&now, &t);
        snprintf(stamp, sizeof(stamp), "%04d%02d%02d-%02d%02d",
                 t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min);
    } else {
        snprintf(stamp, sizeof(stamp), "%lu", (unsigned long)(millis() / 1000));
    }
    snprintf(pathOut, pathMax, "%s/saitama-%s-%s.txt", EXPORT_DIR, nm, stamp);

    SD.remove(pathOut);
    File f = SD.open(pathOut, FILE_WRITE);
    if (!f) return false;

    char line[LINE_MAX];
    bool ok = true;
    int count = 0;
    snprintf(line, sizeof(line), "# Saitama export: %s", cs[0] ? cs : "node");
    ok &= _writeLine(f, line);
    ok &= _writeLine(f, "# Import on another device: copy to /import/ on its SD card.");

    if (withKey) {
        uint8_t prv[64];
        MeshService::instance().getSelfPrvKey(prv);
        ok &= _writeLine(f, "# PRIVATE KEY: anyone with this file can act as this node.");
        if (writeIdentity(line, sizeof(line), prv)) { ok &= _writeLine(f, line); count++; }
        memset(prv, 0, sizeof(prv));
    }

    for (int i = 0; i < contacts::count(); i++) {
        Contact c;
        if (!contacts::get(i, c) || _isZero(c.pubKey, 32)) continue;
        if (writeContact(line, sizeof(line), c.name, c.pubKey, 1)) { ok &= _writeLine(f, line); count++; }
    }
    for (int i = 0; i < repeaters::count(); i++) {
        Repeater r;
        if (!repeaters::get(i, r) || _isZero(r.pubKey, 32)) continue;
        if (writeContact(line, sizeof(line), r.name, r.pubKey, 2)) { ok &= _writeLine(f, line); count++; }
    }
    for (int i = 1; i < 10; i++) {   // slot 0 is Public, which every device has
        uint8_t s[16];
        if (!_slotSecret(i, s)) continue;
        if (writeChannel(line, sizeof(line), _slotName(i), s)) { ok &= _writeLine(f, line); count++; }
    }
    memset(line, 0, sizeof(line));
    f.close();
    if (countOut) *countOut = count;
    OPS_LOG("Transfer", "Exported %d entries to %s%s", count, pathOut, withKey ? " (with key)" : "");
    return ok;
}

}}  // namespace ops::transfer
