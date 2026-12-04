# Saitama

**Standalone MeshCore for the T-Deck: messages that get through, and the tools to see why when they don't. No phone needed.**

[![Latest Release](https://img.shields.io/github/v/release/868meshbot/Saitama)](https://github.com/868meshbot/Saitama/releases/latest)
[![License: GPL v3+](https://img.shields.io/badge/License-GPL%20v3%2B-blue.svg)](LICENSE)
[![T-Deck Plus](https://img.shields.io/badge/T--Deck%20Plus-stable-brightgreen)](https://www.lilygo.cc/products/t-deck)
[![Cardputer ADV](https://img.shields.io/badge/Cardputer%20ADV-beta-orange)](https://docs.m5stack.com/en/core/Cardputer-Adv)
[![MeshCore](https://img.shields.io/badge/mesh-MeshCore-green)](https://github.com/meshcore-dev/MeshCore)
[![Build](https://img.shields.io/github/actions/workflow/status/868meshbot/Saitama/platformio.yaml?branch=main)](https://github.com/868meshbot/Saitama/actions)

Saitama turns a LilyGo T-Deck into a complete [MeshCore](https://github.com/meshcore-dev/MeshCore) node you use on its own: encrypted chat with delivery ticks, offline maps, and the diagnostics you need when a message doesn't arrive (route trace, neighbour scan, live signal figures, packet capture). Your identity and contacts are backed up to the SD card, so a reflash costs you nothing. Free and open source.

<!-- GIF: route trace running on a T-Deck, no phone -->

| Chat with delivery ticks | Offline map | Trace / PCAP | Home: stations heard |
|:---:|:---:|:---:|:---:|
| ![Chat](screenshots/chat.png) | ![Map](screenshots/maps.png) | <!-- screenshot: Trace or PCAP --> | ![Home screen with heard-station rain](screenshots/home.png) |

---

## Install in 2 minutes

### With Launcher (recommended)

[Launcher](https://github.com/bmorcelli/Launcher) (also known as M5Launcher or Pirata Launcher) is a boot menu that installs firmware on the device itself and lets you keep other firmware alongside Saitama.

1. Flash Launcher once from the [Launcher web flasher](https://bmorcelli.github.io/Launcher/) (Chrome or Edge, USB).
2. On the device, open Launcher's menu (press Sel/Enter on its start screen).
3. **T-Deck:** choose **OTA**, connect to Wi-Fi and pick **Saitama** from the [catalog](https://bmorcelli.github.io/Launcher/catalog.html).
   **Cardputer ADV:** copy `saitama-cardputer-adv-X.Y.Z.bin` from [Releases](https://github.com/868meshbot/Saitama/releases/latest) to the SD card and install it from Launcher's **SD** menu (it isn't in the catalog yet).
4. To go back to Launcher later: **Settings > Return to Launcher**.

New to Launcher? Start here: [Installing with the Launcher](https://github.com/868meshbot/Saitama/wiki/Installing-Saitama#installing-with-the-launcher).

### Prebuilt binaries

Download from [Releases](https://github.com/868meshbot/Saitama/releases/latest) and flash with the [ESP web tool](https://espressif.github.io/esptool-js/) or esptool:

| File | Flash at | Use it for |
|---|---|---|
| `saitama-<device>-X.Y.Z-merged.bin` | `0x0` | First install or recovery (replaces Launcher if you have it) |
| `saitama-<device>-X.Y.Z.bin` | `0x10000` | Updating a device that already runs Saitama, or installing through Launcher |

`<device>` is `t-deck-plus` or `cardputer-adv`. T-Deck download mode: hold the trackball, press reset, release both. Cardputer: hold G0 while plugging in USB. Step-by-step: [Installing Saitama](https://github.com/868meshbot/Saitama/wiki/Installing-Saitama).

### Build it yourself

See [Building from source](#building-from-source).

Then read the **[user guide](https://github.com/868meshbot/Saitama/wiki)** ([PDF](docs/Saitama-User-Guide.pdf)): first setup, every app, and troubleshooting.

---

## Why Saitama

**Messages that arrive, and you know they did.**
DMs show delivered / not-delivered ticks and retry automatically, falling back to a flood when a saved route breaks. Routes are remembered across restarts. Sent channel messages show how many times repeaters passed them on. DMs from a saved contact are cryptographically checked and get a green padlock; channel messages can't be verified (anyone with the channel key can post under any name), and Saitama doesn't pretend otherwise.

**See your mesh, not just your messages.**
Trace a route hop by hop with the signal at each repeater. Finder lists every node in direct range. Signal shows RSSI, SNR, noise floor and airtime live. When you need to dig deeper: PCAP capture to the SD card, spectrum and channel scan, a signal generator for antenna tests, and a Bluetooth fox hunt. The home screen shows every station heard this session falling like rain behind your apps.

**Reflash without losing who you are.**
Your node identity, contacts, repeaters, channels and settings are mirrored to the SD card and restored automatically after a reflash or a full erase. Same keys, same contacts, no re-adding everyone.

**Secrets stay sealed.**
Everything secret written to the SD card (channel keys, the identity backup, remembered repeater passwords) is encrypted with AES-256-GCM behind a storage password. Lose the card and the secrets stay locked.

**Fully off-grid.**
No phone, no internet, no account. Offline maps from the SD card with day, night and automatic styles; message history saved to the card; a full keyboard, trackball and touchscreen. When you do want a phone, pair it over Bluetooth and use the official MeshCore apps.

**Built to last the day.**
A CPU governor, radio light sleep with the screen off, LoRa duty cycle or frequency hopping, and a battery history chart with runtime estimates on the Power screen.

---

## Full feature list

<details open>
<summary><b>Messaging</b></summary>

- Public channel plus up to 9 private channels, and direct messages, in a speech-bubble chat
- Delivery ticks and automatic DM retries; routes saved across restarts
- Green padlock on verified DMs; block contacts (DMs and channel posts)
- Replies (`@[Name]`), emoji, unread counts and last-message previews
- "Repeated ×N" on your sent channel messages
- New-message popup with Quick Reply
- Message history per channel and DM on the SD card
- Region scopes: a default flood scope, per-channel scopes and up to 9 saved regions, with a Regions app that asks nearby repeaters which regions they serve
- Adverts by hand (zero hop or flood) or automatically every 3–24 hours
- Share and add contacts by QR code
</details>

<details>
<summary><b>Diagnostics and radio tools</b></summary>

- **Trace**: hop-by-hop route trace with per-hop signal
- **Finder**: zero-hop neighbour scan
- **Heard**: every station heard this session with signal, hops and last seen
- **Signal**: live RSSI, SNR, noise floor, packet counts, airtime
- **PCAP**: capture mesh packets to the SD card
- **Spectrum** and **channel scan**
- **Signal generator** for antenna and range tests
- **BT fox hunt**: find a Bluetooth device by signal, with a proximity beeper
- **Repeater admin**: log in (optionally remembered), status, neighbours, sensor telemetry, change password, access control, regions, set/reset routes
- **Terminal** with serial echo and admin commands
</details>

<details>
<summary><b>Maps and GPS</b></summary>

- Offline OpenStreetMap tiles from the SD card with node positions
- Day, night and auto (follows Night Mode) styles; without night tiles the day tiles are inverted
- GPS skyplot, GPS power modes (off / intermittent / on), or a manual position
- Optional position sharing in adverts and telemetry
</details>

<details>
<summary><b>Security and backup</b></summary>

- MeshCore end-to-end encryption; DMs authenticated (green padlock)
- SD secrets sealed with AES-256-GCM behind a storage password
- Node identity, contacts, repeaters, channels and settings restored from SD after a reflash
- Import your identity, contacts and channels from another MeshCore device, or export them ([Moving to Saitama](https://github.com/868meshbot/Saitama/wiki/Moving-to-Saitama))
- Per-device random Bluetooth pairing PIN
- Telemetry answers only if you allow them (battery, temperature, optional position)
</details>

<details>
<summary><b>Power</b></summary>

- CPU governor; screensaver, then screen off with radio light sleep
- LoRa duty cycle or FHSS; RX boost switch
- Battery history chart and current / runtime estimates per subsystem
- Night Mode: quiet hours with sounds muted
</details>

<details>
<summary><b>Interface and extras</b></summary>

- Full touchscreen (T-Deck), keyboard and trackball on every screen
- Home screen with heard-station rain, two app grids
- English, Italiano, Français, Deutsch or Español for the launcher, Chat, Contacts, message popups and Settings (radio tools and games are English for now); QWERTY, AZERTY and QWERTZ keyboard layouts
- Themes, fonts, brightness; Saitama mesh screensaver
- BLE companion mode for the official MeshCore apps
- MP3 player, picture viewer, file manager
- Games: 2048, Snake, tic-tac-toe
</details>

---

## Is Saitama right for you?

There are several good MeshCore firmwares with an on-device UI. Here's how they compare, from each project's own README (checked November 2026; "not stated" means the README doesn't say, not that the feature is missing).

| | Saitama | [wadamesh](https://github.com/ALLFATHER-BV/wadamesh) | [Cairn](https://github.com/cvhviz/CAIRN) |
|---|---|---|---|
| **Boards** | T-Deck / T-Deck Plus; Cardputer ADV (beta) | T-Deck, Heltec V4 touch (stable); ThinkNode M9, T-Lora Pager, RAK WisMesh Tap and more (beta) | T-Deck, T-Lora Pager, Wio Tracker L1/L2 Pro, Heltec V4 kits, ThinkNode M9 and many more, including nRF52 boards |
| **Use without a phone** | Yes: full keyboard, trackball and touch UI | Yes: on-device touch UI | Yes: touch or keys on the T-Deck |
| **Network diagnostics** | Trace, Finder, Heard, Signal, PCAP, spectrum, channel scan, signal generator, BT fox hunt | Not stated | Spectrum and band scan, Wi-Fi and Bluetooth scanners, repeater scan |
| **Official MeshCore apps** | Yes, over Bluetooth | Not stated | Yes, over Bluetooth or USB |
| **Wi-Fi** | No | Map tile transfer and online tile fallback | OTA updates, file transfer |
| **App SDK** | No | Lua apps | Not stated |
| **Identity backup to SD (encrypted)** | Yes | Not stated | Not stated |
| **Install** | Launcher catalog, web flasher or esptool | PlatformIO build and flash | Web flasher, esptool, UF2, OTA |
| **Licence** | GPL-3.0+ | GPL-3.0+ | MIT |

**Pick Saitama** if you have a T-Deck and want to rely on it without a phone: messages you can see arrive, tools to find out why they didn't, and an identity that survives a reflash.

**Pick something else** if you're on another board ([Cairn](https://github.com/cvhviz/CAIRN) and [wadamesh](https://github.com/ALLFATHER-BV/wadamesh) cover far more hardware), if you want to write your own on-device apps (wadamesh's Lua SDK), or if you want updates over Wi-Fi ([Cairn](https://github.com/cvhviz/CAIRN)).

---

## Supported hardware

| Device | Status | Notes |
|---|---|---|
| LilyGo T-Deck Plus | **Stable** | Primary target, hardware-tested every release |
| LilyGo T-Deck (no Plus) | Untested | Same board without built-in GPS; should work |
| M5Stack Cardputer ADV + Cap LoRa-1262 | **Beta** | Cut-down build, hardware-tested (see below) |

### Cardputer ADV build

The Cardputer ADV (240x135, keyboard only, ESP32-S3FN8 with no PSRAM) gets a
smaller build from the same code, with the same identity, keys, routing,
settings and `/ops/` SD backup as the T-Deck.

| Carousel launcher | Channels | Mesh rain screensaver |
|:---:|:---:|:---:|
| ![Cardputer carousel launcher](screenshots/cardputer-carousel.png) | ![Cardputer channel list](screenshots/cardputer-channels.png) | ![Cardputer Mesh rain screensaver](screenshots/cardputer-rain.png) |

- **Included:** Chat, Contacts, Repeaters (with admin tools), Heard, Finder,
  Advert (send now, zero hop or flood, and the auto interval), Regions, Signal,
  GPS status (text), Map (JPEG tiles, see below), Terminal, Settings. Notification sounds play through the built-in speaker.
- **Launcher:** a carousel, one big icon at a time with its neighbours and a
  live line under it (unread messages, contact and repeater counts, GPS
  fix...). Left/Right move round it. Settings > Launcher switches to a plain
  list instead.
- **Screensaver:** **Mesh rain** — channels, stations and the clock fall
  down the screen, joined by a line when a message arrives.
- **Left out:** spectrum/waterfall, channel scan, signal generator,
  trace, games, PCAP, BT foxhunt, MP3, picture viewer, file manager.
- **Keys:** `;` `.` `,` `/` are up, down, left and right (in a text box, hold
  Fn). Enter (or the G0 button) selects. Fn + `` ` `` (Esc) or Backspace
  goes back and closes popups; any key closes a QR code. Esc or Backspace
  wakes the screensaver, any key wakes a blank screen.
- Settings > Serial Output turns the USB serial log on or off.
- Holds 100 contacts and 60 repeaters (250 each on the T-Deck).

---

## Roadmap

<!-- Confirm before publishing: -->
- Wi-Fi
- Wi-Fi OTA updates
- More boards

---

## Community and support

- **Help and how-to:** the [user guide](https://github.com/868meshbot/Saitama/wiki), including [Troubleshooting](https://github.com/868meshbot/Saitama/wiki/Troubleshooting)
- **Bugs and requests:** [GitHub issues](https://github.com/868meshbot/Saitama/issues)
- **Security issues:** report privately, see [docs/SECURITY.md](docs/SECURITY.md)
- **Contributing:** pull requests go to the `dev` branch; CI must pass before merge. Contributors are listed in [CONTRIBUTORS.md](CONTRIBUTORS.md).

---

## Security details

- Mesh traffic is end-to-end encrypted by MeshCore.
- **Direct messages are authenticated.** Each DM is encrypted and MAC'd with a key only the sender and recipient can derive (from one side's private key and the other's public key), so a DM can't be forged in a contact's name without their private key. Verified DMs show a green padlock beside the sender. The contact's key is trusted from the first advert you save, and the MAC is MeshCore's 2-byte one. Channel messages are not authenticated: anyone with the channel key can post under any name.
- Secrets written to the SD card — channel keys, remembered repeater passwords and the node identity backup — are sealed with AES-256-GCM using a **storage password** (Settings > Storage Password). It starts as `changeme1`; **change it**, or a lifted SD card is as readable as that published default. See [docs/STORED_SECRETS.md](docs/STORED_SECRETS.md).
- The Bluetooth pairing PIN is random per device (Settings > Bluetooth PIN). Changing it unpairs all phones.

---

## Map tiles

Map tiles go on a FAT32-formatted SD card, one folder per style:

```
/maps/osm/day/{z}/{x}/{y}.png      # standard OpenStreetMap
/maps/osm/night/{z}/{x}/{y}.png    # optional dark style (Thunderforest Transport Dark)
```

Tiles use the standard "slippy map" layout: zoom, then x, then y. Example (London, zoom 10): `/maps/osm/day/10/511/340.png`. Cards with the older flat layout (`/maps/osm/{z}/{x}/{y}.png`) still work and are used as day tiles.

**Settings > Map Style** chooses Day, Night or **Auto** (default): Auto shows night tiles while Night Mode is active. With no night tiles, the day tiles are shown colour-inverted at night, so a dark map needs no extra download.

**Option 1 — included CLI script:**

```bash
python3 scripts/download_tiles.py \
    --output /Volumes/SD/maps/osm \
    --lat 51.5 --lng -0.1 --radius 20 --zoom 10-14
```

`--output` is the `maps/osm` folder; the script adds `day/` (or `night/` with `--style night`). See `scripts/download_tiles.py --help` for full options. Respect the [OSM tile usage policy](https://operations.osmfoundation.org/policies/tiles/) — rate-limited to 2 req/s.

Night tiles (`--style night`) come from Thunderforest and need an API key (`--apikey` or `THUNDERFOREST_API_KEY`). Thunderforest only permits bulk/offline downloading on its [Small Business or higher plans](https://www.thunderforest.com/pricing/), so the script also requires `--i-have-a-bulk-download-plan`. Without such a plan, rely on the inverted day tiles.

**Cardputer ADV:** uses its own small baseline JPEG tiles at `/maps/osm/{z}/{x}/{y}.jpg`, made by `scripts/map_tiles_cardputer.py`. OpenStreetMap's server blocks bulk downloads, so you need a provider that allows offline use: we use [Thunderforest](https://www.thunderforest.com/), which needs an **API key** and a [Small Business or higher plan](https://www.thunderforest.com/pricing/) for bulk downloading:

```bash
python3 scripts/map_tiles_cardputer.py --lat 51.50 --lon -3.70 \
    --url "https://tile.thunderforest.com/atlas/{z}/{x}/{y}.png?apikey=YOUR_KEY"
```

`--bounds S W N E` downloads a box instead, `--dry-run` counts the tiles first, and `--from /Volumes/SD/maps/osm/day` converts existing T-Deck PNG tiles without downloading. Copy the resulting `sdcard/maps` folder to the root of the card. Full guide: [Map and GPS](wiki/Map-and-GPS.md).

**Option 2 — GUI tool ([map-tiles-downloader](https://github.com/tekk/map-tiles-downloader)):**

A graphical downloader with a map preview. Draw a bounding box, pick zoom levels, and export standard OSM tiles; make sure the result is laid out as `{z}/{x}/{y}.png` under `maps/osm/day`.

```
Output path: /Volumes/SD/maps/osm/day
```

---

## Building from source

### Prerequisites

- [PlatformIO](https://platformio.org/) installed (CLI or VS Code extension)
- USB-C cable
- A LilyGo T-Deck or T-Deck Plus, or an M5Stack Cardputer ADV with the Cap LoRa-1262

### Build

```bash
git clone --recurse-submodules https://github.com/868meshbot/Saitama.git
cd Saitama
pio run -e t-deck          # T-Deck / T-Deck Plus
pio run -e cardputer-adv   # Cardputer ADV
```

### Flash

Hold the trackball center button, press the reset button on the side, then release both. The T-Deck is now in DFU mode.

**First time / recovery (merged binary):**
```bash
pio run -e t-deck -t upload
# Or manually with the merged binary:
esptool.py --chip esp32s3 --port /dev/ttyUSB0 write_flash 0x0 saitama-merged.bin
```

**Cardputer ADV:** hold G0 while plugging in USB for download mode, then
`pio run -e cardputer-adv -t upload`, or flash
`saitama-cardputer-adv-X.Y.Z-merged.bin` at `0x0` (8 MB flash).

**Updating:** flash the app-only `saitama-<device>-X.Y.Z.bin` at `0x10000`, over USB or through Launcher. Saitama has no Wi-Fi, so it doesn't update itself over the air; Launcher's OTA menu is what downloads a new version.

A merged image (or `pio run -t upload`) overwrites Launcher if it's installed.

### Versioning and releases

Saitama follows [Semantic Versioning](https://semver.org/) with pre-release tags:

- **`-rc.N`** — release candidate. Final testing.
- **(none)** — stable release.

Current version: **1.6.7** (compiled and tested on LilyGo T-Deck Plus and M5Stack Cardputer ADV)

Each release includes two firmware binaries per device:
1. **App-only** (`saitama-<device>-X.Y.Z.bin`) — flash at `0x10000`, for updates and Launcher installs
2. **Merged** (`saitama-<device>-X.Y.Z-merged.bin`) — bootloader + partitions + app, flash at `0x0`

See [docs/VERSIONING.md](docs/VERSIONING.md) for full details.

### Branches

| Branch | Purpose |
|--------|----------|
| `main` | Stable releases. Tagged with versions. Don't push directly. |
| `dev` | Active development. PRs go here. CI must pass before merge. |
| `lvgl9` | Experimental — LVGL 9.5.0 port. Not for production use. |

Workflow: contribute to `dev` via PR. When stable, merge to `main` and tag a release.

### Project structure

```
Saitama/
├── src/
│   ├── main.cpp                  # Entry point: setup() + loop()
│   ├── version.h                 # Release version
│   ├── features.h                # Per-board feature switches and sizes
│   ├── hardware/
│   │   ├── Board.h/cpp           # T-Deck hardware: power, display, keyboard, trackball, touch, GPS, battery
│   │   └── cardputer/            # Cardputer ADV board
│   ├── mesh/
│   │   ├── MeshService.h/cpp     # MeshCore bridge: messages, contacts, routes, region scopes, BLE companion
│   │   └── Fhss.h/cpp            # Frequency hopping
│   ├── bt/
│   │   └── BTCompanionService.h/cpp  # BLE companion transport (MeshCore apps)
│   ├── map/
│   │   └── MapEngine.h/cpp       # Offline tile renderer
│   ├── games/                    # Game logic: 2048, tic-tac-toe, snake
│   ├── ui/
│   │   ├── UIScreen.h/cpp        # LVGL init, input drivers, main UI tick, screensaver, notifications
│   │   ├── ScreenBoot            # Splash screen
│   │   ├── ScreenLauncher        # Home page (heard-station rain) + two app grids
│   │   ├── ScreenHome            # Chat: channel list, conversations, DMs
│   │   ├── ScreenContacts        # Contacts: filter, signal bars, actions, Details, Block
│   │   ├── ScreenRepeaters       # Repeaters: filter, signal bars, actions, admin login/panel
│   │   ├── ScreenHeard           # Stations heard this session
│   │   ├── ScreenRegions         # Region discovery + saved regions
│   │   ├── ScreenFinder          # Zero-hop neighbour scan
│   │   ├── ScreenTrace           # Hop-by-hop route trace
│   │   ├── ScreenMap             # Offline map with node positions
│   │   ├── ScreenSettings        # Settings
│   │   ├── ScreenTerminal        # Terminal + USB serial console
│   │   ├── ScreenSignal          # Radio stats: RSSI/SNR/noise, packets, airtime
│   │   ├── ScreenPower           # Battery history and power estimates
│   │   ├── ScreenSpectrum, ScreenChanScan, ScreenSigGen, ScreenPcap, ScreenFoxhunt  # Radio tools
│   │   ├── ScreenMP3Player, ScreenPicViewer, ScreenFileManager                    # Media and files
│   │   ├── Screen2048, ScreenSnake, ScreenZeroXZero                                       # Games
│   │   ├── ScreenPlaceholder     # GPS skyplot
│   │   ├── cardputer/            # Cardputer launcher, map, screensaver, key navigation
│   │   ├── ScopePicker           # Shared region-scope dropdown
│   │   ├── ListFilter            # Type-to-filter box for lists
│   │   ├── QRPopup               # QR code sharing
│   │   ├── Emoji.h/cpp, emoji/   # Emoji image font
│   │   ├── font_montserrat_*_ext.c  # Extended-Latin fonts
│   │   └── Theme.h/cpp           # Colours, fonts, text cleanup, signal bars
│   └── utils/
│       ├── Config.h/cpp          # Settings (NVS + /ops/settings.json)
│       ├── Contacts.h/cpp        # Saved contacts (/ops/contacts.json)
│       ├── Repeaters.h/cpp       # Saved repeaters (/ops/repeaters.json)
│       ├── Regions.h/cpp         # Saved region scopes
│       ├── Crypto.h/cpp          # AES-256-GCM sealing for secrets on SD
│       ├── IdentityBackup.h/cpp  # Encrypted node identity backup
│       ├── BtPin.h/cpp           # Bluetooth pairing PIN
│       ├── SDCard.h/cpp          # SD mount, /ops/ files, message logs, SD watchdog
│       ├── Sound.h/cpp, MP3Player.h/cpp  # Speaker: notification sounds, MP3 playback
│       ├── GpsMgr.h/cpp          # GPS power modes
│       ├── Keymap.h/cpp, Lang.h/cpp  # Keyboard layouts, UI languages
│       ├── LoopStats.h/cpp       # Main-loop timing
│       ├── PsramJson.h           # PSRAM allocator for large JSON files
│       └── Log.h                 # Serial logger
├── lib/
│   ├── MeshCore/                 # Git submodule (mesh protocol) — not modified
│   └── lv_conf.h                 # LVGL configuration (the one the build uses)
├── docs/                         # ARCHITECTURE, HARDWARE, STORED_SECRETS, SECURITY, FHSS, MAP_SYSTEM, VERSIONING, …
├── scripts/                      # Map tile downloaders, user guide PDF builder, emoji assets
├── wiki/                         # User guide source (published to the GitHub wiki)
├── platformio.ini
├── partitions.csv
└── LICENSE                       # GPL-3.0
```

### Architecture

```
┌─────────────────────────────────┐
│          UI (LVGL 8.3)          │
│ Home │ Chat │ Map │ Settings │ …│
├─────────────────────────────────┤
│            App Logic            │
│   Messages │ Contacts │ Config  │
├─────────────────────────────────┤
│       Hardware Abstraction      │
│  Board │ Keyboard │ GPS │ LoRa  │
├─────────────────────────────────┤
│      MeshCore (C++ library)     │
│   Routing │ Encryption │ Radio  │
├─────────────────────────────────┤
│        ESP32-S3 Hardware        │
└─────────────────────────────────┘
```

- **MeshCore** handles all mesh networking: routing, encryption, packet handling
- **Board** abstracts T-Deck peripherals: display, keyboard, trackball, GPS, LoRa radio
- **App Logic** manages messages, contacts, settings, map state
- **UI** renders everything through LVGL with a consistent dark theme

Large buffers live in PSRAM and are allocated at startup, keeping the scarce internal RAM free for Bluetooth, encryption and the SD driver.

---

## Credits

- [MeshCore](https://github.com/meshcore-dev/MeshCore): the mesh networking library Saitama is built on
- [NavBoxLib](https://github.com/t413/NavBoxLib) by t413: the T-Deck map renderer
- [LVGL](https://lvgl.io/), [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI), [ArduinoJson](https://arduinojson.org/)
- [LilyGo T-Deck](https://github.com/Xinyuan-LilyGO/T-Deck) hardware reference
- Everyone in [CONTRIBUTORS.md](CONTRIBUTORS.md)

Developed with AI-assisted tooling; every release is tested on real hardware.

## Licence

GNU General Public License v3.0 or later. See [LICENSE](LICENSE). Dependency licences: MeshCore (MIT), LVGL (MIT), TFT_eSPI (MIT), ArduinoJson (MIT).
