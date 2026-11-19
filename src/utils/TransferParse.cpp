// Saitama — TransferParse.cpp
// Copyright 2026 Saitama — GPL-3.0-or-later

#include "TransferParse.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

namespace ops { namespace transfer {

static int _nib(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

// Exactly 2*n hex digits from s[0..len) into out.
static bool _hex(const char* s, size_t len, uint8_t* out, size_t n)
{
    if (len != n * 2) return false;
    for (size_t i = 0; i < n; i++) {
        int hi = _nib(s[2 * i]), lo = _nib(s[2 * i + 1]);
        if (hi < 0 || lo < 0) return false;
        out[i] = (uint8_t)((hi << 4) | lo);
    }
    return true;
}

// URL-decodes s[0..len) into out (cut to outMax-1), '+' as a space.
static void _urlDecode(const char* s, size_t len, char* out, size_t outMax)
{
    size_t o = 0;
    for (size_t i = 0; i < len && o + 1 < outMax; i++) {
        char c = s[i];
        if (c == '%' && i + 2 < len && _nib(s[i + 1]) >= 0 && _nib(s[i + 2]) >= 0) {
            c = (char)((_nib(s[i + 1]) << 4) | _nib(s[i + 2]));
            i += 2;
        } else if (c == '+') {
            c = ' ';
        }
        out[o++] = c;
    }
    out[o] = '\0';
}

// Finds query parameter `key` in q[0..len); sets *v / *vlen.
static bool _param(const char* q, size_t len, const char* key, const char** v, size_t* vlen)
{
    size_t kl = strlen(key);
    size_t i = 0;
    while (i < len) {
        size_t end = i;
        while (end < len && q[end] != '&') end++;
        if (end - i > kl && strncmp(q + i, key, kl) == 0 && q[i + kl] == '=') {
            *v = q + i + kl + 1;
            *vlen = end - (i + kl + 1);
            return true;
        }
        i = end + 1;
    }
    return false;
}

// meshcore://<hex>: a MeshCore packet holding an advert (header, optional
// transport codes, path length + path, then pub key 32, timestamp 4,
// signature 64, app data: flags, optional lat/lon and extras, name).
static LineKind _parseAdvert(const char* h, size_t hl, Line& out)
{
    uint8_t pkt[255];
    if (hl < 2 || hl % 2 || hl / 2 > sizeof(pkt) || !_hex(h, hl, pkt, hl / 2)) return out.kind;
    size_t n = hl / 2, i = 0;
    uint8_t header = pkt[i++];
    if (((header >> 2) & 0x0F) != 0x04) return out.kind;          // not an advert
    uint8_t route = header & 0x03;
    if (route == 0x00 || route == 0x03) i += 4;                    // transport codes
    if (i >= n) return out.kind;
    uint8_t pl = pkt[i++];
    uint8_t hashSz = (uint8_t)((pl >> 6) + 1);
    if (hashSz == 4) return out.kind;
    i += (size_t)(pl & 63) * hashSz;                                // path
    if (i + 32 + 4 + 64 + 1 > n) return out.kind;                   // + flags byte
    const uint8_t* pub = pkt + i;
    const uint8_t* ts  = pkt + i + 32;
    const uint8_t* sig = pkt + i + 36;
    const uint8_t* app = pkt + i + 100;
    size_t appLen = n - (i + 100);
    if (appLen > 32) appLen = 32;                                   // MAX_ADVERT_DATA_SIZE

    uint8_t flags = app[0];
    size_t a = 1;
    if (flags & 0x10) a += 8;                                       // lat, lon
    if (flags & 0x20) a += 2;
    if (flags & 0x40) a += 2;
    if (a > appLen) return out.kind;
    if (flags & 0x80) {
        size_t nl = appLen - a;
        if (nl > sizeof(out.name) - 1) nl = sizeof(out.name) - 1;
        memcpy(out.name, app + a, nl);
        out.name[nl] = '\0';
    }
    memcpy(out.key, pub, 32);
    uint8_t t = flags & 0x0F;
    out.type = (t >= 1 && t <= 4) ? t : 1;
    out.fromAdvert = true;
    memcpy(out.sig, sig, 64);
    memcpy(out.signedMsg, pub, 32);
    memcpy(out.signedMsg + 32, ts, 4);
    memcpy(out.signedMsg + 36, app, appLen);
    out.signedLen = (uint8_t)(36 + appLen);
    out.kind = LineKind::Contact;
    return out.kind;
}

LineKind parseLine(const char* line, Line& out)
{
    memset(&out, 0, sizeof(out));
    out.kind = LineKind::Bad;
    if (!line) return out.kind;

    while (*line == ' ' || *line == '\t') line++;
    size_t len = strlen(line);
    while (len && (line[len - 1] == '\r' || line[len - 1] == '\n' ||
                   line[len - 1] == ' '  || line[len - 1] == '\t')) len--;
    if (len == 0 || line[0] == '#') return out.kind = LineKind::Skip;

    static const char kId[] = "identity:";
    if (len > sizeof(kId) - 1 && strncasecmp(line, kId, sizeof(kId) - 1) == 0) {
        const char* h = line + sizeof(kId) - 1;
        while (*h == ' ' || *h == '\t') h++;
        if (_hex(h, len - (size_t)(h - line), out.key, 64))
            out.kind = LineKind::Identity;
        return out.kind;
    }

    static const char kContact[] = "meshcore://contact/add?";
    static const char kScheme[]  = "meshcore://";
    static const char kChannel[] = "meshcore://channel/add?";
    const char* v; size_t vl;
    if (len > sizeof(kContact) - 1 && strncmp(line, kContact, sizeof(kContact) - 1) == 0) {
        const char* q = line + sizeof(kContact) - 1;
        size_t ql = len - (sizeof(kContact) - 1);
        if (!_param(q, ql, "public_key", &v, &vl) || !_hex(v, vl, out.key, 32)) return out.kind;
        if (_param(q, ql, "name", &v, &vl)) _urlDecode(v, vl, out.name, sizeof(out.name));
        out.type = 1;
        if (_param(q, ql, "type", &v, &vl) && vl == 1 && v[0] >= '1' && v[0] <= '4')
            out.type = (uint8_t)(v[0] - '0');
        out.kind = LineKind::Contact;
        return out.kind;
    }
    if (len > sizeof(kChannel) - 1 && strncmp(line, kChannel, sizeof(kChannel) - 1) == 0) {
        const char* q = line + sizeof(kChannel) - 1;
        size_t ql = len - (sizeof(kChannel) - 1);
        if (!_param(q, ql, "secret", &v, &vl) || !_hex(v, vl, out.secret, 16)) return out.kind;
        if (!_param(q, ql, "name", &v, &vl) || vl == 0) return out.kind;
        _urlDecode(v, vl, out.name, sizeof(out.name));
        out.kind = LineKind::Channel;
        return out.kind;
    }
    if (len > sizeof(kScheme) - 1 && strncmp(line, kScheme, sizeof(kScheme) - 1) == 0)
        return _parseAdvert(line + sizeof(kScheme) - 1, len - (sizeof(kScheme) - 1), out);
    return out.kind;
}

// ── Writers ──────────────────────────────────────────────────────────

static size_t _put(char* out, size_t outMax, size_t o, const char* s)
{
    size_t l = strlen(s);
    if (o + l + 1 > outMax) return (size_t)-1;
    memcpy(out + o, s, l + 1);
    return o + l;
}

static size_t _putHex(char* out, size_t outMax, size_t o, const uint8_t* b, size_t n)
{
    static const char kH[] = "0123456789abcdef";
    if (o == (size_t)-1 || o + n * 2 + 1 > outMax) return (size_t)-1;
    for (size_t i = 0; i < n; i++) {
        out[o++] = kH[b[i] >> 4];
        out[o++] = kH[b[i] & 15];
    }
    out[o] = '\0';
    return o;
}

// URL-encodes everything but letters, digits and -_.~
static size_t _putUrl(char* out, size_t outMax, size_t o, const char* s)
{
    static const char kH[] = "0123456789ABCDEF";
    if (o == (size_t)-1) return o;
    for (; *s; s++) {
        unsigned char c = (unsigned char)*s;
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            if (o + 2 > outMax) return (size_t)-1;
            out[o++] = (char)c;
        } else {
            if (o + 4 > outMax) return (size_t)-1;
            out[o++] = '%'; out[o++] = kH[c >> 4]; out[o++] = kH[c & 15];
        }
    }
    out[o] = '\0';
    return o;
}

static size_t _done(char* out, size_t outMax, size_t o)
{
    if (o == (size_t)-1) { if (outMax) out[0] = '\0'; return 0; }
    return o;
}

size_t writeIdentity(char* out, size_t outMax, const uint8_t prv[64])
{
    size_t o = _put(out, outMax, 0, "identity: ");
    if (o != (size_t)-1) o = _putHex(out, outMax, o, prv, 64);
    return _done(out, outMax, o);
}

size_t writeContact(char* out, size_t outMax, const char* name,
                    const uint8_t pub[32], uint8_t type)
{
    char t[4];
    snprintf(t, sizeof(t), "%u", (unsigned)(type >= 1 && type <= 4 ? type : 1));
    size_t o = _put(out, outMax, 0, "meshcore://contact/add?name=");
    o = _putUrl(out, outMax, o, name ? name : "");
    if (o != (size_t)-1) o = _put(out, outMax, o, "&public_key=");
    if (o != (size_t)-1) o = _putHex(out, outMax, o, pub, 32);
    if (o != (size_t)-1) o = _put(out, outMax, o, "&type=");
    if (o != (size_t)-1) o = _put(out, outMax, o, t);
    return _done(out, outMax, o);
}

size_t writeChannel(char* out, size_t outMax, const char* name, const uint8_t secret[16])
{
    size_t o = _put(out, outMax, 0, "meshcore://channel/add?name=");
    o = _putUrl(out, outMax, o, name ? name : "");
    if (o != (size_t)-1) o = _put(out, outMax, o, "&secret=");
    if (o != (size_t)-1) o = _putHex(out, outMax, o, secret, 16);
    return _done(out, outMax, o);
}

}}  // namespace ops::transfer
