/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* Device protocol: SysEx over USB-MIDI for the installer's complete backup and restore (web/DEVICE_PROTOCOL.md).
 *   F0 7D 46 4C cmd args.. F7     (7D = non-commercial ID, "FL")
 * INFO (1) names the firmware and its capabilities; BACKUP_LIST / BACKUP_GET / BACKUP_PUT (65-67) read and
 * restore the device. Every request gets a reply with the same cmd (an unknown one: no payload). Frames arrive
 * through sx_frame (usb.c), replies leave through ota_wire_send(). (Felucca's web editor and its commands 2..64,
 * 72..81 are gone: Terracotta is edited on the device.) */
#define ED_HDR0 0x7D
#define ED_HDR1 0x46
#define ED_HDR2 0x4C
enum { ED_INFO = 1, ED_BACKUP_LIST = 65, ED_BACKUP_GET, ED_BACKUP_PUT };

static uint8_t ed_out[320] __attribute__((section(".pool")));   /* (BACKUP_GET: 256 bytes as pack7, 303 bytes) */
static uint32_t ed_n;

static void ed_begin(uint32_t cmd)
{
    ed_out[0] = 0xF0;
    ed_out[1] = ED_HDR0;
    ed_out[2] = ED_HDR1;
    ed_out[3] = ED_HDR2;
    ed_out[4] = (uint8_t)cmd;
    ed_n = 5;
}
static void ed_b(uint32_t v)
{
    if (ed_n < sizeof ed_out - 1u)
        ed_out[ed_n++] = (uint8_t)(v & 0x7Fu);
}
static void ed_str(const char *s, uint32_t max)   /* ASCII, 0-terminated */
{
    uint32_t i;
    for (i = 0; s && s[i] && i < max; i++)
        ed_b((uint8_t)s[i] & 0x7Fu);
    ed_b(0);
}
static void ed_send(void)
{
    ed_out[ed_n++] = 0xF7;
    ota_wire_send(ed_out, ed_n);
}

/* pack7 bytes -> out (at most max): their count, 0 if malformed */
static uint32_t ed_unpack7(const uint8_t *a, uint32_t na, uint8_t *out, uint32_t max)
{
    uint32_t n = 0;                                 /* groups: msb byte, then up to 7 bytes */
    while (na && n < max) {
        uint32_t m = *a++, j;
        na--;
        uint32_t k = na > 7u ? 7u : na;
        if (!k || n + k > max || (m >> k))
            return 0;                              /* incomplete group, overflow, or unused mask bits */
        for (j = 0; j < k; j++, na--)
            out[n++] = (uint8_t)(*a++ | ((m >> j) & 1u) << 7);
    }
    return na ? 0u : n;
}
static uint8_t ed_buf[256] __attribute__((aligned(4), section(".pool")));   /* (BACKUP_PUT's chunk) */

/* a flash write from the installer while the transport runs: stop it first (the erase silences the audio and
 * stalls the sequencer; the device's own SAVE refuses with "STOP TO SAVE") */
static int ed_flash_stop(void)
{
    uint32_t t0 = fm1_ms;
    if (!transport_busy())
        return 0;
    transport_req = 2;
    while ((song.playing || chain_busy()) && fm1_ms - t0 < 100u)          /* the audio ISR stops it at its next block */
        fm1_wdt_feed();
    return song.playing || chain_busy();
}

#include "editor_backup.c"

static void ed_handle(const uint8_t *f, uint32_t n)   /* f: the bytes between F0 and F7 */
{
    if (n < 4u)
        return;
    uint32_t cmd = f[3];
    const uint8_t *a = f + 4;
    uint32_t na = n - 4u;
    if (cmd == ED_INFO && na)
        return;
    if (cmd >= ED_BACKUP_LIST && cmd <= ED_BACKUP_PUT)
        autosave_hold();                                /* (a transfer: no autosave meanwhile, project.c) */
    ed_begin(cmd);
    if (cmd == ED_INFO) {
        ed_str("FELUCCA " FELUCCA_VERSION, 24);
        ed_b(0x42); ed_b(1); ed_b(3);                   /* tag 42 v1: bit 0 full-backup read, bit 1 restore */
    } else
        (void)ed_backup_handle(cmd, a, na);
    ed_send();
}

/* Main loop: return 1 only for an observed, still-owned non-protocol frame.
 * After an empty check the ISR may publish a request, so the caller must
 * not independently poll OTA then: it would consume that request as not its own. */
static int ed_service(void)
{
    const uint8_t *p;
    uint32_t n;
    if (!ota_frame_get(&p, &n))
        return 0;
    if (n < 4u || p[0] != ED_HDR0 || p[1] != ED_HDR1 || p[2] != ED_HDR2)
        return 1;                                         /* sx_ready holds this frame for OTA */
    if (p[3] >= ED_BACKUP_LIST) {                          /* large frames: handled in place, then freed */
        ed_handle(p, n);
        ota_frame_done();
        return 0;
    }
    {
        static uint8_t f[64];
        uint32_t k = n > sizeof f ? sizeof f : n, i;
        for (i = 0; i < k; i++)
            f[i] = p[i];
        ota_frame_done();                                  /* free the frame buffer before replying */
        ed_handle(f, k);
    }
    return 0;
}
