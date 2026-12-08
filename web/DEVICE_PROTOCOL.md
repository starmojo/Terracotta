# Terracotta device protocol (SysEx over USB-MIDI)

The firmware side is `firmware/src/editor.c` and `firmware/src/editor_backup.c`; the host side is
`web/fm1backup.js`, used by the installer page (`web/index_pkg.html`) to save a complete backup before an
update or a return to the official firmware, and to restore one. `tests/editor_test.c`, `tests/backup_test.c`,
`tests/robust_test.c`, `tests/fuzz_ed.c` and `web/test_backup.mjs` cover it.

Terracotta has no web editor: sounds, sequences and settings are edited on the device. Felucca's editor
commands (2..64, 68..81: parameters, steps, presets, projects, user samples, live sync, tracks, motion, song,
MENU settings, MIDI LEARN, the CUSTOM palette) are gone, and so is any compatibility with Felucca's archives.

## Framing

A request is `F0 7D 46 4C <cmd> <args...> F7`:

- `7D` is the non-commercial SysEx ID.
- `46 4C` is "FL".

Every request gets one reply with the same header and `<cmd>`. A command the firmware does not know gets a
reply without a payload; `INFO` with arguments gets none. Every data byte is 7 bit. MIDI realtime bytes may
occur inside SysEx; another status aborts the partial frame.

| Item | Encoding |
| --- | --- |
| u32 | 5 bytes, 7 bits each, LSB first; the last byte is 0..15 |
| string | ASCII bytes, ended by a 0 byte |
| pack7 | groups of up to 7 bytes: a byte of their top bits (bit k = byte k's bit 7), then the bytes' low 7 bits |

**One request at a time.** Wait for the reply (about 10-50 ms) before sending the next. The device holds one
incoming SysEx frame until the main loop has answered it; a frame that arrives before then is dropped whole
(no reply), never taken in part. Any frame up to the largest request (a 256-byte `BACKUP_PUT` piece: 306 bytes on
the wire) is safe at full speed; no pacing between bytes is needed.

**Port.** The device's MIDI port is named "Felucca" (USB 1209:0001). Updates use the same port with other SysEx
(the `F0 22 24 35 …` keys, `00 59 …` frames: `web/fm1ota.js`).

## Commands

| cmd | name | request | reply |
| --- | --- | --- | --- |
| 1 | `INFO` | (none) | the firmware's name and version (string, `FELUCCA vX.Y.Z`), then tagged blocks: `42 01 caps` |
| 65 | `BACKUP_LIST` | (none) | `1, rc, count`, then per object `id, size u32, crc u32` |
| 66 | `BACKUP_GET` | `id, offset u32, count lo, count hi` | `id, rc, offset u32, count lo, count hi`, the data as pack7 |
| 67 | `BACKUP_PUT` | `op, id, ...` (below) | `op, id, rc` |

`42 01 caps`: bit 0 = `BACKUP_LIST` / `BACKUP_GET` (read), bit 1 = `BACKUP_PUT` (restore); this firmware sends 3.
A host reads the tags after the name's terminator; there is no other field.

## Full backup

Requests name objects, never flash addresses.

| id | object | size |
| --- | --- | --- |
| 0 | the music being played now, as a project | the project record's size |
| 1 | settings (palette, speaker, HOLD time, favorites, panel calibration, ...) | the settings record's size |
| 2..5 | PROJECT slots 1..4 | the project record's size, or 0 if empty |
| 6, 7 | user preset banks (slots 1..16, 17..32) | the bank's size, or 0 if empty |

Every object is at most 3840 bytes.

Reading: `BACKUP_LIST` stops the transport, takes a snapshot of the running music and answers `1, rc, 8` and the
eight objects in the order above, each `id, size u32, crc u32` (CRC-32, zlib). The other objects are read as they
are in RAM or flash. `BACKUP_GET` then reads an object in pieces of 1..256 bytes. Check each object's CRC against
the list; if it differs the device changed, so start again.

Restoring, per object:

- Begin: `0, id, size u32, crc u32`. The size must be the record's size for its id (0 empties a slot or a bank).
- Data: `1, id, offset u32, pack7`, the offsets in order, at most 256 decoded bytes per piece. A piece that gets
  no reply was not taken: abort and begin the object again.
- Commit: `2, id`. The device checks the length and the CRC, validates the content, then writes.
- Abort: `3, id`.

Nothing is written before the commit. Id 0 replaces the music now playing (RAM only); ids 1..7 are written to
flash, and settings and presets are applied too. `web/fm1backup.js` sends ids 2..7 first, then 1, then 0 last. A
failed restore can leave earlier objects restored; the file is still the source.

| rc | Meaning |
| --- | --- |
| 0 | ok |
| 1 | invalid: arguments, id, size, offset or count |
| 2 | validation failed: CRC, length or content at commit (and a running music that cannot be packed) |
| 3 | stop playback first (`LIST` and `PUT` stop it themselves, and answer 3 if it does not stop in 100 ms; `GET` answers 3 while it plays) |
| 4 | flash write failed |
| 5 | stale: no `LIST` yet, the USB bus was reset, 15 s with no `PUT` request, or a project save / load reused the staging RAM (for `GET`, of id 0 only). Start again with `LIST` / `BACKUP_PUT` begin |

`BACKUP_LIST` answers `1, rc, 0` when rc is not 0. `GET` and `PUT` answer id 127 when they got no arguments.
A `LIST` replaces the snapshot, and a `PUT` begin ends it: a `GET` after a begin gets rc 5.

## Archive file

`fm1backup.js` saves `{format: "terracotta-backup", version: 1, firmware, created, objects}`, each object
`{id, size, crc, data}` (data in base64), all eight ids in order. It validates every byte (sizes, CRCs, ids,
the running music and settings present) before the first `BACKUP_PUT`.
