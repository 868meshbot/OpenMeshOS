// Saitama — TransferParse unit tests (host-side, no Arduino)
// Copyright 2026 Saitama — GPL-3.0-or-later
//
// Build and run on a desktop:
//   c++ -std=c++14 test/test_transfer_parse.cpp src/utils/TransferParse.cpp -o /tmp/tp && /tmp/tp

#include "../src/utils/TransferParse.h"
#include <cstdio>
#include <cstring>

using namespace ops::transfer;

static int s_fail = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #c); s_fail++; } } while (0)

int main()
{
    Line l;
    char buf[300];

    // Blank, comment, junk
    CHECK(parseLine("", l) == LineKind::Skip);
    CHECK(parseLine("   \r", l) == LineKind::Skip);
    CHECK(parseLine("# hello", l) == LineKind::Skip);
    CHECK(parseLine("hello", l) == LineKind::Bad);

    // Identity: 128 hex, case-insensitive prefix, spaces, CRLF
    uint8_t prv[64];
    for (int i = 0; i < 64; i++) prv[i] = (uint8_t)(i * 3 + 1);
    CHECK(writeIdentity(buf, sizeof(buf), prv) > 0);
    strcat(buf, "\r");
    CHECK(parseLine(buf, l) == LineKind::Identity);
    CHECK(memcmp(l.key, prv, 64) == 0);
    CHECK(parseLine("IDENTITY:  00", l) == LineKind::Bad);           // too short
    CHECK(writeIdentity(buf, 50, prv) == 0 && buf[0] == '\0');       // buffer too small

    // Contact round trip, name with spaces and symbols
    uint8_t pub[32];
    for (int i = 0; i < 32; i++) pub[i] = (uint8_t)(0xF0 - i);
    CHECK(writeContact(buf, sizeof(buf), "Bob & Co/1", pub, 2) > 0);
    CHECK(parseLine(buf, l) == LineKind::Contact);
    CHECK(strcmp(l.name, "Bob & Co/1") == 0);
    CHECK(memcmp(l.key, pub, 32) == 0);
    CHECK(l.type == 2);

    // Contact as apps share it: parameter order differs, '+' for space, no type
    char hex[65];
    for (int i = 0; i < 32; i++) snprintf(hex + i * 2, 3, "%02X", pub[i]);
    snprintf(buf, sizeof(buf), "meshcore://contact/add?public_key=%s&name=Alice+Smith", hex);
    CHECK(parseLine(buf, l) == LineKind::Contact);
    CHECK(strcmp(l.name, "Alice Smith") == 0 && l.type == 1);
    CHECK(parseLine("meshcore://contact/add?name=x&public_key=abcd", l) == LineKind::Bad);

    // Channel round trip
    uint8_t sec[16];
    for (int i = 0; i < 16; i++) sec[i] = (uint8_t)(i * 17);
    CHECK(writeChannel(buf, sizeof(buf), "Hikers", sec) > 0);
    CHECK(parseLine(buf, l) == LineKind::Channel);
    CHECK(strcmp(l.name, "Hikers") == 0 && memcmp(l.secret, sec, 16) == 0);
    CHECK(parseLine("meshcore://channel/add?name=&secret=00112233445566778899aabbccddeeff", l) == LineKind::Bad);
    CHECK(parseLine("meshcore://channel/add?name=a&secret=0011", l) == LineKind::Bad);

    // Long name is cut, not overrun
    snprintf(buf, sizeof(buf), "meshcore://channel/add?name=%s&secret=00112233445566778899aabbccddeeff",
             "abcdefghijklmnopqrstuvwxyzabcdefghijklmnop");
    CHECK(parseLine(buf, l) == LineKind::Channel && strlen(l.name) == 31);

    // Advert packet as the official apps export a contact: flood route, a
    // 2-hop path of 1-byte hashes, then pub key, timestamp, signature, app data
    // (flags = repeater | has-lat/lon | has-name, lat, lon, "Carol").
    {
        uint8_t pkt[200]; size_t n = 0;
        pkt[n++] = (0x04 << 2) | 0x01;
        pkt[n++] = 2; pkt[n++] = 0xAA; pkt[n++] = 0xBB;
        for (int i = 0; i < 32; i++) pkt[n++] = pub[i];
        for (int i = 0; i < 4; i++)  pkt[n++] = (uint8_t)(0x10 + i);
        for (int i = 0; i < 64; i++) pkt[n++] = (uint8_t)i;
        pkt[n++] = 0x02 | 0x10 | 0x80;
        for (int i = 0; i < 8; i++)  pkt[n++] = 0x55;
        memcpy(pkt + n, "Carol", 5); n += 5;
        char line[600] = "meshcore://";
        for (size_t i = 0; i < n; i++) snprintf(line + 11 + i * 2, 3, "%02x", pkt[i]);
        CHECK(parseLine(line, l) == LineKind::Contact);
        CHECK(l.fromAdvert && l.type == 2 && strcmp(l.name, "Carol") == 0);
        CHECK(memcmp(l.key, pub, 32) == 0 && l.sig[5] == 5);
        CHECK(l.signedLen == 36 + 14 && memcmp(l.signedMsg + 36 + 9, "Carol", 5) == 0);
        line[11] = '0';       // header 0x01: a request, not an advert
        CHECK(parseLine(line, l) == LineKind::Bad);
        CHECK(parseLine("meshcore://1", l) == LineKind::Bad);
        CHECK(parseLine("meshcore://1100", l) == LineKind::Bad);   // too short
    }

    if (s_fail) { printf("%d failed\n", s_fail); return 1; }
    printf("all transfer parse tests passed\n");
    return 0;
}
