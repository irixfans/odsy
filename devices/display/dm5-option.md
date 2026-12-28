# The DM5 graphics-to-video option: the two-wire path from the X module to the video chip

How the VPro stack drives the DMediaPro DM5, the graphics-to-video-out option that sits in a video breakout box (VBOB) and takes the two DVI outputs of the Dual Channel Display (DCD) daughterboard. First configuration only: the IRIX 6.5.30m `odyssey.so` and the 6.5.30 media `odyssey.a` ([references/irix-files.md](../../references/irix-files.md)); the V12 Octane2. The DM5 is not a host-attached board: it has no PIO window, DMA or interrupt, and the only thing the host can do to it is send messages to one I2C slave. [video-sync-hooks.md](video-sync-hooks.md) section 3 has the survey; this page has the byte-level account. The board itself (cabling, hosts, part numbers, what Discreet does with it) is in the chips repository's [DM5 unit](https://github.com/jamesbraid/chips/blob/main/devices/dm5/README.md), which also has the command bytes as a register file.

Also searched as: DM5, DMediaPro DM5, graphics-to-video out, "DM5 attached" in `gfxinfo`, Denali (the driver's name for the control chip), VBOB daughterboard, SMPTE 259M and 292M preview, `odsyLoadDenali`, two-wire command 16.

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. No hardware was used.

Builds read: `usr/lib/X11/dyDDX/odyssey.so` (N32, sha256 `0fb2a1debd2b3145a2ad962943f7599ca75039a0781fbc8f67f7fa7d5605a600`) and `builds/6.5.30-media/usr/cpu/sysgen/IP30boot/odyssey.a` (member `odsy_ddc.o`, sha256 of the archive `16a46ad763bd9be0bf5634b31cb6a85298e138f5c0f8de6c2987711b1dd5cc67`).

## 1. What the option is

- **Established, published** (*DMediaPro DM5 Graphics-to-Video-Out User's Guide*, 007-4515-001, printed pp. 1-2, 5-6, 9-10): the DM5 daughterboard sits in a VBOB. It needs a VPro V12 or higher with the Dual Channel Display option, IRIX 6.5.16 or later (6.5.16 needs a patch). Two 2-meter DVI cables go from DVI (L) and DVI (R) of the DCD to `DVI IN 0` and `DVI IN 1` of the DM5; the DVI cable to the monitor comes from `DVI OUT`, so the DM5 passes the monitor signal through. The DM5 converts the digital pixels to SMPTE 259M (NTSC and PAL timing) or SMPTE 292M (720p and 1080i) and takes a genlock reference through the VBOB. `dmconf -destination active -vpro format=... -dm5 format=...` starts the output, `gfxinfo` prints "DM5 connected to port 0" when everything is wired, and a power-cycled VBOB needs the `dmconf` command again. Only VBOBs of part 013-2746-004 or later can be upgraded on site.
- **Established** (`gfxinfo`, `dmconf` strings): `gfxinfo` prints "DM5 attached" and "DM5 attached to Dual Channel %d"; `dmconf` has a "DM5 Format:" menu with twelve formats (1080i 50, 59.94 and 60, 1080p 23.98, 24 and 25, 1080psf 23.98, 24 and 25, 525i 59.94, 625i 50, 720p 60) and refuses an area that is not inside the VPro area ("DM5/DM7 area must be fully contained within VPro area"). The same `dmconf` carries the DM7 (a different board, the PCI GVO option).

## 2. The request and its framing

**Established** (`odsyLoadDenali..NC`, `odyssey.so` 0x16e0390 to 0x16e0cc8; `odsy_i2c_cmd`, `odsy_ddc.o` 0x2314). Every DM5 write is one `ioctl(fd, 0x6f640021, request)` of a 48-byte block: halfword 1 at +0, command 16 (write the video chip) as a halfword at +2, one command byte at +6, the port 1 as a word at +8, the payload length in bytes at +16 (four bytes per payload word), a pointer at +24 to the payload words, and the acknowledge mode 1 as a halfword at +40. Command 15 reads the chip.

The kernel turns a write into this message for the slave at 7-bit address 0x77 (bus bytes 0xee to write, 0xef to read): byte 0 is the payload word count plus 2, byte 1 is 0, byte 2 is the command byte of the request, then the low byte of each payload word, count plus 3 bytes in all. A request with command byte 0xa4 and the words 1 and 7 is `04 00 a4 01 07`.

**The message is not one bus transfer.** `odsy_i2c_write_denali` (`odsy_i2c.o` 0x30cc) calls `odsy_i2c_write_denali_byte` (0x2660) once per message byte, and that routine issues its own start with address 0xee, sends the one byte and stops. A reply is read the same way: `odsy_i2c_read_denali_byte` (0x1540) starts with 0xef, takes one byte without acknowledging it and stops. Every address and every written byte must be acknowledged (status bit 8 clear). So the slave has to assemble a message from a run of one-byte transfers, using the length byte; that it does so on the far side is **inferred**, since SGI ships this. **Established** for the controller sequence ([driver-functions.md](../../software/kernel/driver-functions.md)). Around each message and reply, both routines set both clock-speed fields of the word at display address 0x2700 (read back at board +0x233804; the kernel notes call it 0x3804) to 6 and restore it afterwards (**established**). By the format compiler's table that code is the slowest, divisor 768 ([two-wire controller](../pbj/i2c-controller.md#clock-divider); **inferred**).

A reply (`odsy_i2c_read_denali`, 0x1d64) is a length byte followed by that many data bytes, at most 32. A length of 5 is treated as 10. Command 15 writes nothing first: it reads one reply, stores the length in the request's halfword at +20 and, when the length is under 32, copies that many words to the pointer at +32 (**established**, `odsy_i2c_cmd` 0x27c8 to 0x2838).

**Which port carries it** depends on how the DM5 was found. The board record word at +704 holds the probe result ([section 5](#5-what-a-model-needs)). When it is 4, `odsy_i2c_cmd` ignores the request's port and uses the main port (port record at board +0xb3e0), with no other set-up. Otherwise it uses the option port and, around the message, routes it through the option card's device at 7-bit address 0x1f: read register 5; if bit 1 of the word is set (channel 1) write register 0 as 0x20 and register 5 with bit 5 set, else write register 0 as 0x10 and register 5 with bit 5 cleared; send; then write register 0 as 0x30. **Established** (0x2920 to 0x29b4, 0x2b0c and 0x2c8c). That registers 0 and 5 select the DCD channel is **inferred** from that pattern. Registers 0 and 5 also carry the DDC channel selection for the monitors, and the same device holds the card's identity (register 0, low nibble 3 for dual channel) and the DCD reset-done bit (register 3, bit 1).

## 3. What the X module sends

**Established** (`odsyLoadDenali..NC`, as read; "pairs" are the high and the low byte of one word of the combination block, each as its own payload word; m is the block's word at +0x1484, the SD branch is taken when m is 12 or 13, the two standard-definition formats of the table below). Ten requests, in this order:

| # | Command byte | Payload words | SD differences |
|---|---|---|---|
| 1 | 0xa4 | 1, 7 | 3, 7 |
| 2 | 0xa4 | 3, 10 | 1, 9 |
| 3 | 0xa2 | 16 words: 5; the pairs of block words +0x14a4, +0x14a8, +0x14ac, +0x14b0, +0x14b4 and +0x14b8; then block words +0x14bc and +0x14c0; then 5 when m is 2, 3, 5, 7, 10 or 15, otherwise 4 | first word 6; the +0x14b8 pair is decreased by 1 first when m is 12; last word 1 |
| 4 | 0xa1 | 1 word: 176 when block word +0x300 is 1, otherwise 128 | 11 when that word is 1, otherwise 8 |
| 5 | 0xa0 | 3, 1 | 3, 2 |
| 6 | 0xa9 | 4 words: pairs of block words +0x148c and +0x1490 (the input rectangle origin) | same |
| 7 | 0x9d | 1 word: block word +0x14c8 | same |
| 8 | 0xa0 | 2, 1 | 2, 2 |
| 9 | 0x99 | 1 word: block word +0x1488 | same |
| 10 | 0x98 | 14 words: the pairs of block words +0x14a4 to +0x14b8 (the same pairs as request 3), then block words +0x14bc and +0x14c0 | same |

A failure of any request prints "odsy I2C sendbytes platform param: ioctl failed. command = 0x%x retval = %d" and ends the routine; the routine then copies the block's rectangle, sync and gamma words into the head table. Two other routines use the chip: `odsySetChannelInputRectangle..IC` (0x156f690) sends command byte 0xa9 with the four pair words, and the screen control 11 in `odsySetCntrl..ID` (0x16a56d0) sends 0x9b with one word, 1 or 0, for blanking ([odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)). The ioctls run back to back with no delay or reply read between them. The word values are **established** as above. `dmconf` fills the variable words (read in the chips repository's [DM5 unit](https://github.com/jamesbraid/chips/blob/main/devices/dm5/README.md#format-selector-and-the-bytes-taken-from-dmconf)): +0x300 is the sync source (0 internal, 1 external), +0x1488 the colour space, +0x14c8 the decimation filter, +0x148c and +0x1490 the input origin, and +0x14a4 to +0x14c0 a per-format raster table. That the first three raster words are total samples per line, active samples per line and total lines per frame is **inferred** from the values matching the named rasters.

**Established** (`usr/gfx/dmconf`, sha256 `c575ec8d95fcd01d2febfb0851b9bcacabb66e2882b983ac61976d130a516ae7`; the string-to-number routine at 0x1000d880, its caller at 0x1000e234, and `vfcModifyDmxCombination` at 0x10010260). The `format=` string of the graphics-to-video output becomes the parsed command's word +0x16c4, and `vfcModifyDmxCombination` copies it to block word +0x1484. So m is:

| m | `format=` | m | `format=` |
|---|---|---|---|
| 1 | `1080I_5994` | 8 | `1080P_25` |
| 2 | `1080I_60` | 9 | `1080PsF_2398` |
| 3 | `1080I_50` | 10 | `1080PsF_24` |
| 4 | `720P_5994` | 12 | `525I_5994` |
| 5 | `720P_60` | 13 | `625I_50` |
| 6 | `1080P_2398` | 14 | `1080P_2997` |
| 7 | `1080P_24` | 15 | `1080P_30` |

No string gives 11, and the menu's 1080psf 25 has no command-line spelling in this binary.

**The loader's condition.** It runs only when the block word at +0x1484 and the X board record's word at +0x1d0 are both nonzero. That record is the kernel's board information, which starts at board record +200 (`gf_OdsyInfo`), with its first 40 bytes of generic header dropped, so +0x1d0 is the same word as board record +704 and as the one `gfxinfo` prints at +0x1f8: the DM5 probe result. So the X server writes nothing to the DM5 unless the probe found one (**established** for `gf_OdsyInfo`, `gfxinfo` and the X module's offsets; the 40-byte shift is **inferred** from the compositor, monitor and option-card words lining up the same way). The same word gates the input-rectangle and blanking messages, which also act only on the last head, and keeps the mode load from switching the timing generator to the board's external genlock ([odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)).

**One more message follows later.** The loader stores 4 (HD) or 3 (SD) in a byte at +0x138 of the X server's private record. Each later timing-table load (`odsyLoadTimingTable`, 0x170b8dc to 0x170ba04) reduces a value of 3 or more by 2 and sends nothing; a load that finds 1 or 2 sends one more 0xa4 request and clears the byte: (3, 10) for 1, (1, 9) for 2, so the second load after an HD format sends the pair the SD loader uses, and the reverse. A failure prints "Error resetting dm5". **Established**; why the pairs cross over is **unknown**.

## 4. The same command set on the InfiniteReality side

**Established** (read in the chips repository's TVO pages from the display-generator firmware): the InfiniteReality firmware sends the HD GVO breakout box packets with the same framing (`DoDGRqstVBOBCommand`: length byte, zero byte, command byte, payload bytes) to the same slave: it writes to 0xee and uses 0xef only for reply reads, as the VPro driver does, and its configuration packets use the same command bytes: 0x98 with a 14-byte format info block, 0x99 with a format byte, 0xa0 with the pairs (2, Z) and (3, Z), 0xa2 with a 16-byte payload, 0xa4 with the pairs (1, 7) and (3, 10) for HD and (3, 7) and (1, 9) for SD, and 0x9b for blanking. The values of the 0xa0 and 0xa4 requests above equal the firmware's, case by case. **Inferred**: the receiving device behind the DVI cables is the same on both, the VBOB's control processor, which the VPro driver calls "Denali"; the TVO packets' second byte (1 rather than 0) and the commands 0x9a and 0xa4 index 8 appear only on the InfiniteReality side.

## 5. What a model needs

A guest without a DM5 needs nothing: with no slave at 0x77 the probe finds no DM5, the board word stays 0 and no other DM5 message is ever sent.

**The probe** (`odsy_probeDenaliChannel`, `odsy_denali.o` 0x0; **established**). It reads reply lengths until one is 0 (up to 101 tries, 100 microseconds apart), sends the message `02 00 40`, waits 300 microseconds and reads replies up to ten times, 10 microseconds apart, until a reply's length byte is 10 (or 5). It looks only at the length; the data bytes are read and ignored. A failed read or write ends the probe. `odsyInitDBE` calls `odsy_ProbeDenali` with a flag:

- flag set, on a dual-channel card: probe channel 0 and then channel 1 on the option port, routed through the card's registers 0 and 5 as in [section 2](#2-the-request-and-its-framing); a success stores 1 or 3 in board record +704;
- flag clear: probe the main port with no routing; a success stores 4.

`gfxinfo` prints "DM5 attached" for 4 and "DM5 attached to Dual Channel N" with N = bit 1 of the word for 1 or 3 ([vpro-tool-functions.md](../../software/userland/vpro-tool-functions.md)).

**The slave.** To be found and driven it has to:

1. acknowledge 0xee and 0xef and every written byte;
2. collect one byte per write transfer and end a message after its first byte plus 1 bytes;
3. return 0 to a one-byte read while it has no reply queued;
4. after the message `02 00 40`, return 10 and then ten bytes of any value, one per read transfer;
5. accept the command bytes of [section 3](#3-what-the-x-module-sends) without replying. Nothing reads a status after them.

On a dual-channel card the slave sits behind the option port's routing, so the card's device at 0x1f must identify as dual channel and hold registers 0 and 5. The X server also sends nothing until the loaded combination has a nonzero format selector. Nothing is needed for video data: the pixels travel over the DVI cables, never through the host, and the DM5 has no register window, DMA or interrupt.

The X server's platform parameter 0x1f issues command 15 and returns the first reply word, or 0 on failure ("odsy I2C vbob platform param"). No caller that passes 0x1f was found in `xsetmon`, `setmon`, `sting`, `cmp_flash` or `libGL.so`: a search for the literal in each, which would miss a computed id (**inferred** that no shipped client uses it).

## Unknown

| Item | Settled by |
|---|---|
| What each command byte does in the box; what the raster words mean to it; why the late 0xa4 pair crosses HD and SD | the VBOB operating firmware (not in any held package) or a capture of the port |
| What a reply carries besides its length, what command 15 returns, and whether the box reports lock or error; why a length of 5 means 10 | the VBOB firmware |
| What the option card's registers 0 and 5 select, bit by bit | the card's schematic or a capture of the two-wire port |
| Whether a DM5 ever answers on the main port of a single-channel card (the software probes there; the guide requires the Dual Channel Display option) | a `gfxinfo` listing from such a system |
| The box's state after power-on | the VBOB firmware |

## Behaviour checklist

| Item | Answer |
| --- | --- |
| register map | [the request and its framing](#2-the-request-and-its-framing) and [the command bytes](#3-what-the-x-module-sends); as a register file, the chips [DM5 registers](https://github.com/jamesbraid/chips/blob/main/devices/dm5/registers.md) |
| reset values | Unknown: no reset value of anything in the box is known; would be settled by the VBOB firmware |
| bring-up sequence | [the probe](#5-what-a-model-needs), then [the ten requests and the later one](#3-what-the-x-module-sends) |
| interrupts | none: no driver code path takes one from the DM5 (established for the IP30 kernel driver); whether the box can raise one is Unknown, settled by the card's schematic |
| DMA and descriptor formats | not applicable: pixels go over the DVI cables ([what the option is](#1-what-the-option-is)) |
| byte order | 16-bit values go high byte first, one payload word each ([what the X module sends](#3-what-the-x-module-sends)) |
| error behaviour | a refused acknowledge or timeout fails the ioctl and ends the X sequence ([framing](#2-the-request-and-its-framing)); what the box reports is Unknown, settled by its firmware |
| timing and ordering | [one transfer per byte](#2-the-request-and-its-framing), [the probe's waits](#5-what-a-model-needs) and [the request order](#3-what-the-x-module-sends) |
| revision differences | the box needs DM5 firmware, not the HD GVO one (007-4636-001 p. 1); the port used depends on the option card ([framing](#2-the-request-and-its-framing)) |
| software expectations | [what a model needs](#5-what-a-model-needs) |
| pixel formats and arithmetic | the format selector table in [what the X module sends](#3-what-the-x-module-sends); conversion inside the box is Unknown, settled by its firmware |
| algorithms | not applicable on the host: it only sends values from `dmconf`'s tables |
| errata and driver workarounds | the probe's 5-as-10 length rule ([what a model needs](#5-what-a-model-needs)); no other workaround is read |
| board wiring | [what the option is](#1-what-the-option-is) |

Checklist: complete

## Cold read

Last read at 11f77be4d5ac on 2026-12-28, with the QEMU VPro model at b9ee65669ee1: 8 gaps fixed, 7 hardware-only, 2 model approximations listed below.

Hardware-only (each needs the box, its firmware or the card's schematic): what the command bytes do; the reply contents and error reporting; the reset state; what registers 0 and 5 select bit by bit; why the late 0xa4 pair crosses over; whether a single-channel system ever has a DM5; whether the box can raise an interrupt.

Model approximations:

- The model has no slave at 0x77 and no device at 0x1f: every transfer it does not claim is acknowledged and reads zero, so the card is not dual channel, the probe runs on the main port, sees only zero lengths and finds no DM5. That matches a system without the option.
- The QEMU manual's page for the box describes each message as one transfer from start to stop. That is the InfiniteReality firmware's shape; the VPro driver sends one transfer per byte, so a slave written to that description would not work with IRIX on VPro.
