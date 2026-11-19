# Moving to Saitama

Coming from another MeshCore device or firmware? You can bring your **identity**
(the key that is "you" on the mesh), your **contacts and repeaters**, and your
**channels** with you. Keep your identity and everyone who already has you saved can
still send you direct messages.

Everything goes through a plain text file on the SD card.

## The transfer file

A `.txt` file with one item per line. Lines can be in any order; blank lines and
lines starting with `#` are ignored.

```
# My old node
identity: 9f3c…(128 hex characters)
meshcore://11c0…(a contact, as the MeshCore apps export it)
meshcore://contact/add?name=Bob&public_key=…(64 hex)&type=1
meshcore://channel/add?name=Hikers&secret=…(32 hex)
```

| Line | What it is |
|---|---|
| `identity: <128 hex>` | Your private key. Only the first one in a file is used. |
| `meshcore://<hex>` | A contact exported from the official MeshCore apps or `meshcore-cli`. Saitama checks its signature and skips it if it has been changed. |
| `meshcore://contact/add?name=…&public_key=…&type=…` | A contact as a share link or QR code. Type 2 is a repeater; anything else is a contact. |
| `meshcore://channel/add?name=…&secret=…` | A private channel with its 16-byte key in hex. |

## Getting your data out of the old device

**Your identity (private key).** Stock MeshCore companion firmware can export it:

- **meshcore-cli:** connect to the old device and run `private_key`. It prints 128 hex
  characters. Put them after `identity: ` in the file.
- **The MeshCore app:** if your app version offers exporting the private key, copy
  the key it shows.
- **A repeater or room server:** `get prv.key` on its serial console.

**Contacts.** Export each one as a link: in the app's share option, or with
`meshcore-cli export_contact <name>` (prints a `meshcore://` link). Paste one link per
line.

**Channels.** Use the channel's share link (`meshcore://channel/add?…`), or write the
line yourself from the channel name and its key in hex (`meshcore-cli channels` lists
them).

> **Your private key is a password.** Anyone who has it can read your direct messages
> and send messages as you. Keep the file to yourself, and delete it from the card once
> it has been imported.

## Importing

1. Make a folder called `import` at the top of the SD card and put the file in it.
2. On Saitama, open **Settings > Backup & Restore > Import** and pick the file.
3. Saitama shows what's in it before changing anything:
   - whether it holds an identity, and that it **replaces** the one this node has;
   - how many contacts and repeaters, and how many you already have;
   - how many channels, and any that won't fit (9 private channels at most);
   - any lines it couldn't read.
4. Tick what you want and press **Import**. The **Identity** box is never ticked for
   you.
5. If you imported an identity, Saitama restarts with it. Send an advert afterwards so
   nearby nodes hear the "new" you.

Contacts you already have keep their saved routes; nothing is listed twice. A channel
is skipped if you already have it with the same name and key.

From the Terminal: `import <file>.txt` imports contacts and channels;
add `--identity` to take the identity as well.

## Exporting

**Settings > Backup & Restore > Export** writes
`/export/saitama-<name>-<date>.txt` with your contacts, repeaters and private
channels, in the format above. Copy it to `/import` on another device's card to load
it there.

Tick **Include my private key** only when you're moving your identity to another
device. The key is written **unencrypted**: delete the file once it has been
imported.

From the Terminal: `export`, or `export --with-key`.

## Between two Saitama devices

You don't need a transfer file. Saitama keeps its own backup in `/ops/` on the SD
card (identity encrypted with your storage password). Move the card, or copy `/ops/`,
and enter the storage password when asked. See [Backup and security](Backup-and-Security).

## After the move

- **Send an advert** (Advertise app on the T-Deck, Advert on the Cardputer) so nodes
  learn your current position and name.
- **Use one device at a time.** Two devices with the same identity on the air confuse
  routing and acknowledgements. Switch the old one off, or give it a new identity.
- Routes to imported contacts are learned again as messages flow; the first DM to each
  may go out as a flood.
