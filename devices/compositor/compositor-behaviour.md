# Compositor: attachment, probe, use and what is observed

How the compositor is found, reached and driven, and what real boards report. Release IRIX 6.5.30m, IP30 and IP35 `odyssey.a`, `usr/gfx/gfxinfo`, the X module `odyssey.so` and the `STINGRAY` install files. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. Registers are in [compositor-registers.md](compositor-registers.md); the probe's routine-level entries are in [the compositor probe](../../software/kernel/compositor-probe.md), the firmware files in [compositor install files](../../software/firmware/compositor-files.md) and the X module routines in [odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md).

Also searched as: compositor probe, compositor word, board word +700, compositor register 0x57, CCX_I2C_PORT_ENUM, tile windows, CCX_TILE_F0_X, registers 0x23 to 0x2a, CCX_VTC_VID_CNT, CCX_NIC_0, registers 0x5a and 0x5b, "Compositor port 0 attached to channel 0", "USB Compositor", hyperpipe tiling, genlock, cmp_flash, CHIC flash, gfxinfo, TilingMode, pixel average, stereo tiling.

## Where it sits and how it is reached

- **Two-wire bus only, established.** Every access the shipped software makes is an I2C transfer. The compositor answers at chip address bytes `0xaa` (write) and `0xab` (read) for the CCX logic, `0xac` and `0xad` for CTX, and `0xd4` and `0xd5` for the CHIC flash controller (the table headings in [compositor-registers.md](compositor-registers.md)). The driver reaches it over the option port (display addresses `0x2740`/`0x2741`) once the option-card probe has run, which is the normal case, and over the main port (`0x2780`/`0x2781`) only when that probe was skipped. The port controller is [i2c-controller.md](../pbj/i2c-controller.md).
- **Register access on the wire, established** (kernel `odsyCompositorRegRead` and `odsyCompositorRegWrite`, `sting` `writeReg`). A write is a start, the write address byte, the register number, the data and a stop. A read is a start, the write address byte, the register number, a repeated start with the read address byte, the data and a stop. CCX and CHIC registers carry four data bytes and CTX registers two, least significant byte first in both directions: the kernel sends byte 3 of its big-endian word first and stores the first byte received as the low byte ([driver functions](../../software/kernel/driver-functions.md), `odsy_i2c_read_comp_reg4`). That the chips expect that order is **inferred** from the shipped diagnostic comparing read values with fixed defaults such as `CTX_ID` 0x86b7.
- **Two routes from software, established.** The kernel probes it at back-end initialisation (below). The X module sends a register request (address byte, register, data) over the device `/hw/compositor/N` with a private request (`0x636d7004`, a 20-byte request) when the board's compositor word names a USB-attached compositor link; every other case goes to the board kernel with request `0x6f640025` ([odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)). The USB route takes only address bytes `0xaa`/`0xab` (target 1, CCX), `0xd4`/`0xd5` (target 0, CHIC) and `0xa5` (target 3, the identity store read below), and never a read of CCX register `0x57`; CTX (`0xac`/`0xad`) is not sent over it, so the module reaches CTX only through the kernel request. On either route a write (address byte bit 0 clear) is dropped with nothing sent when the compositor word's bits 2:1 are set.
- **Identification record, established.** A separate 76-byte record holds length-prefixed strings read from a serial store at I2C device byte `0x52` (manufacturer, product name, serial number, part number, dash level) after the compositor probe succeeds, or filled by the X module from a board offset in register 3 of that store and handed to the board with request `0x6f640027`. The offset is in units of 8 bytes plus 6, each string is preceded by a length byte whose low five bits count it, and the diagnostic names the five strings manufacturer, product name, serial number, part number and revision (`readCompositorNIC`, [tool functions](../../software/userland/vpro-tool-functions.md)). Both readers fetch one byte per register read. The kernel takes three strings, of at most 14, 10 and 6 characters, and fails the read if the second is longer (`odsy_ReadCompositorNic`, [driver functions](../../software/kernel/driver-functions.md)).

## The compositor word

**Established** (both kernels' `odsy_ProbeCompositor`, `odsyInitDBE` and `odsy_hpipe_discover`). The word is at +700 of the kernel's board record, +500 of the board-information reply and +0x1cc of the X module's record. Zero means no compositor.

| Bits | Meaning | Source |
| --- | --- | --- |
| 0 | a compositor was probed | the probe forces it to 1 |
| 2:1 | compositor port this board is plugged into, 0 to 3 | bits 1:0 of register 0x57 |
| 3 | channel of the dual-channel option that answered | the probe loop |
| 15:8 | number of a USB compositor, one-based | register 0x57, then ORed with register 0x5a during pipe discovery for type 1 |
| 31:28 | type: 0 reached over the two-wire bus, 1 USB | register 0x57 |

The other bits are register 0x57 as read. No software read here tests them.

## Probe and bring-up

**Established** (disassembly of the IP30 and IP35 kernel, identical in both for the two compositor routines; the I2C routines differ in one displacement for a driver-state flag).

1. Back-end initialisation zeroes the compositor word (board record +700), then reads compositor register `0x57` as a 32-bit word: chip byte `0xaa` selects the register, `0xab` reads it. One channel is tried, or each of two in turn when the option-card halfword is 3, stopping at the first success. The channel selection on the option board is an I2C write sequence on the option port whose failures the probe ignores.
2. A read fails when the start with `0xaa`, the register-number byte, or the repeated start with `0xab` is not acknowledged. Acknowledge is status bit 8 clear. After each address byte (every start, including the repeated one) the driver polls bit 8 up to 400 times, 100 microseconds apart, so a refused byte costs 40 ms. The register-number byte is different: bit 8 is sampled once after the transfer-done wait. A failure on every channel stores 0 in the compositor word, and the probe returns 1.
3. Success stores the register value with bits 3:1 replaced by its bits 1:0 shifted up, bit 3 set to the channel number and bit 0 forced to 1. An empty register therefore gives the word `0x1`: port 0, channel 0, type 0.
4. When the probe succeeds with type 0 in bits 31:28 and bits 2:1 clear, the kernel reads the identification record (device byte `0x52`) with the same channel choice. If that read fails the compositor word is zeroed again, so for such a board a compositor is reported only if both reads succeed. A successful read leaves family byte `0xff` in the record. With a nonzero port or any nonzero type the identification read is skipped. The IP30 and IP35 `odsyInitDBE` both test type 0 and then port 0; the shorter "type not 1" wording in [kernel.md](../../software/kernel/kernel.md) misses the other cases.
5. A failed data phase of the final four-byte read is not reported: `odsyCompositorRegRead` returns 0 without storing the result, and `odsy_ProbeCompositor` never initialises the stack word it passed. The compositor word is then built from whatever that stack slot held, with bits 3:1 rewritten and bit 0 set, so the board reports a compositor unless the identification read also applies and fails. **Established** (both routines' instructions); the value itself depends on earlier stack use and is not defined.

The option-card probe is separate: it reads register 0 of the device at I2C address `0x1f` on the option port, and low nibble 3 selects the dual-channel halfword used above.

## What gfxinfo prints

**Established.** gfxinfo prints the compositor block only when the word at offset 500 of the 588-byte reply to board-information request `0x66` is nonzero. `Compositor port P attached to channel C nic 0x...` reads P from bits 2:1 and C from bit 3; when bits 31:28 are 1 the line starts `USB Compositor N`, N being bits 15:8 minus 1. The `nic 0x...` value is a `%p` of an address 512 bytes into gfxinfo's own reply buffer, not board data: it is `0x1004a768` in most captures and `0x1004a72c` in one, and carries no information about the compositor. `CMP:` lines print only in verbose mode: `CMP:  No NIC serial number available.` when the family byte (record +10) is zero or bit 0 of the record's first word is set, `CMP:  NIC #:` plus the serial, part and name strings when it is filled.

## What real boards report

**Established.** Across 99 published gfxinfo and hinv records of an Odyssey board (forum threads 86, Usenet posts 5, web pages 8; Octane2 34, Fuel 28, Octane 10, Tezro 8, Onyx 350 5, Origin 350 2, machine not recorded 12; emulator captures excluded), 95 print no compositor line, so their compositor word was zero, and 4 do:

| Machine | Lines |
| --- | --- |
| Octane2, dual-channel option (two captures) | `Compositor port 0 attached to channel 0` |
| Fuel | `Compositor port 1 attached to channel 0`, `CMP:  No NIC serial number available.` |
| Onyx 350 | `USB Compositor -1 port 0 attached to channel 0`, `CMP:  NIC #:` with a real serial |

The dual-channel option does not imply a compositor: 26 of the 28 records that print `Dual Channel Display option` print no compositor line. The Onyx 350 record shows a type-1 word with a real serial, which the probe's skip path cannot produce on its own; where that serial came from is **unexplained** by the probe path. The other writer of that record is the X module: for a board with a nonzero compositor number it sends the compositor's 76-byte identity record to the kernel with the private request `0x6f640027` (`odsySetupCompositorInfo`, [odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)), so the serial is **inferred** to arrive that way on a running X server. That reading has a gap: the X-module path needs a nonzero number in bits 15:8 of the compositor word, and the printed "USB Compositor -1" is bits 15:8 minus 1, so it implies zero there. **Test that settles it:** run `gfxinfo -vv` on an Onyx 350 with a USB compositor once before the X server starts and once with it running; a serial that appears only after the server is up names the X-module push, and one present before names a kernel path not read here.

**Inferred.** A board with no compositor leaves at least one probe transfer unacknowledged or the identification read failing, since those are the only driver paths that store a zero compositor word after a completed initialisation. The simplest reading is that the compositor's chip address gets no answer and status bit 8 stays set, as on an open-drain bus with no device.

## How the X module drives it

**Established** (X module routines in [odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md), diagnostic routines in [tool functions](../../software/userland/vpro-tool-functions.md), kernel `odsy_hpipe.o`); the module takes the compositor timing and tiling paths only when the board's compositor word is set.

- **Combination load.** `odsyLdCombination` reads a `.cmb` file and loads the VPro format. On a port-0 board, when the file names a compositor format, it then loads that format, runs the genlock set-up when `SyncSrc` is 1, writes the tile windows and ends with the register 0 control word.
- **Format load.** For a compositor format the module writes register 0 = 1 (stop), register 1 = 0x1c31, the external clock generator and transmitter (below), register 0 = 1 again, then the timing generator: register 0x1f sixteen times (index c in bits 29:26, c repeated in three nibbles at 25:16), registers 2 and 3 for 32 line entries (index in bits 20:16; line count in bits 7:0, line type in bits 3:0), register 4 (line length), and for each nonzero one of 36 edge tables registers 5 and up (edge index in bits 29:26, position in bits 25:16, low nibble 0xf). It ends with register 0x2d = 2 then 1 (gamma), 0x53 = 0x4c4c4c (converter gain), a `CHIC_MASTER_RESET` write of 0 and register 0 = 0x4020 (start). What the fields do inside the chip is **inferred** from the register names.
- **Register 0** (`CCX_VTC_VID_CNT`). 1 stops the output and 0x4020 starts it. The combination load writes the word below. The diagnostic's `last_write_to_vid_cntl` builds the same one without bits 4:3 and 21.

| Bits | Set from the combination file |
| --- | --- |
| 4:3 | 2 when `TilingMode` is 4, else 0 |
| 5 | always 1; cleared and set again around a tile update |
| 14, 15, 16 | the second, third and first `SyncComponent` words |
| 17, 19 | `CSyncPolarity` |
| 18 | `VSyncPolarity` |
| 20 | `SyncOutput` |
| 21 | 1 when `TilingMode` is 5 (stereo) |

  The kernel's hyperpipe attributes change the same two fields in its own copy of register 0 and write that: attribute 3 (stereo) drives bit 21 and attribute 4 (pixel average) sets bits 4:3 to 2 (`gfP_OdsyHPsetAttrib`; attribute numbers from the public `glxext.h`). So `TilingMode` 4 is pixel average (**inferred**). The effect of bit 5 is unknown; a register description or a trace of a fitted board would settle it.
- **Tile windows.** For tile k from 0 to 3, register `0x23 + k` takes the first column divided by 4 in bits 9:0 and the end column divided by 4 in bits 25:16; register `0x27 + k` takes the first line in bits 11:0 and the end line in bits 27:16. Both ends are exclusive. The X module takes `Pipe0kRectX1`, `RectX2`, `RectY1` and `RectY2` from combination record offsets `0x310 + 16k`, `0x318 + 16k`, `0x314 + 16k` and `0x31c + 16k`; it writes in the order `0x23`, `0x27`, `0x24`, `0x28`, `0x25`, `0x29`, `0x26`, `0x2a`. In the shipped 1280x1024 four-tile file tile 0 is x 0 to 640, y 0 to 512, giving `0x00a00000` and `0x02000000` ([combination files](../../software/video/display-files.md#combinations-of-formats-for-the-compositor)).
- **Hyperpipe tiling.** The kernel writes the same eight registers itself, with x, y, width and height per member board and a zero word for an absent member, on hyperpipe configure, destroy and attribute changes (`odsy_program_compositor_tiling`): `0x23` to `0x26`, then `0x27` to `0x2a`. It does not touch bit 5 on this path. For a type-1 word with a nonzero number it calls `usb_comp_update_tiles` instead, which is a weak symbol in `odyssey.a` that only logs and fails unless another module supplies it.
- **Pipe identity.** During pipe discovery the kernel writes a 48-bit identifier (bytes 17 to 22 of the identity record) from each port-0, type-0 board into registers 0x5a (first four bytes) and 0x5b (last two), and each board on another port reads them back to find its compositor. A type-1 board, on any port, instead reads 0x5a alone and ORs it into its compositor word; the X module numbers each USB compositor there by writing the one-based number shifted left 8. So 0x5a and 0x5b are read and written and seen from every port (**inferred** for the chip), although the diagnostic's table marks them read-only. The table's defaults, 0x4b484837 and 0x3639, spell "KHH769" in ASCII, which looks like one such identifier (**inferred**).
- **Genlock.** From a sync-format file it writes registers `0x41` to `0x44`, `0x40` and `0x50`, then writes the external clock generator at `0x4c` through register `0x55`. Each external write is three words: device address with 0x1300, sub-register with 0x1200 and data with 0x1a00. Those upper bits match the start, transfer, send and stop bits of the [PB&J two-wire controller](../pbj/i2c-controller.md), so `0x55` drives a second master of the same design (**inferred**). The diagnostic polls bit 1 of generator register 0x12 for lock after a genlocked load.
- **Pixel clock.** The pixel clock of a compositor format must be at least 100 MHz and below 210 MHz. The module searches a divider n from 3 to 129, keeping only n with 0.008 <= 12/n <= 0.5 (so n from 24 up). It takes m as the target in MHz times n over 12, rounded down, and keeps the pair whose achieved value m x 12 / n is nearest the target, requiring 100 < 2 x achieved < 500 (the search starts at a distance of 99.0). It writes the clock generator at `0x4c` and the video transmitter at `0x70`. The arithmetic and register writes are in the entry for `odsyLoadCompositorTiming`.
- **Timing request.** The kernel's `0x6f640024` (load compositor timing) returns 0 and does nothing; all programming is by register requests.
- **Numbering.** The X module numbers every open compositor through the USB device (register `0x5a`, above) before it first queries the pipes.
- **Flash.** The updater `cmp_flash` writes the programmable-logic images through the CHIC registers; the images are `ccx.mcs` (flash `0x0`, version 1.2.2) and `ctx1.mcs` (flash `0x188000`, version 1.0.0) in the install of this release ([compositor install files](../../software/firmware/compositor-files.md)). Register 0 takes a flash address, register 1 starts a program sequence, register 3 takes its words and register 2 ends it; a read writes the address, writes 0 to register 4 and reads register 4. `CHIC_STATUS` bits: 0 CCX configured, 1 CTX configured, 2 set or 3 clear means flash busy, 4 read word ready, 5 configuration running. Writing 0 to register 6 or 7 loads CCX or CTX from the address in register 0; register 8 stops a configuration, 9 resets the clock logic and 10 resets CCX (`TEST_PROMread`, `ccx_config`, `flash_xilinx` in the tool functions).

## What the published user's guides say

007-4602-003 (Scalable Graphics Compositor User's Guide), printed pages 2 to 4, with 007-4602-001 and -002 and 007-4489-001 held; they describe the product the software calls the compositor, with VPro V12 boards as its InfinitePerformance pipes. **Established** as statements of the document. The compositor has four DVI single-link digital video inputs of up to 165 MHz pixel clock each, combined into one digital output; a selectable pixel-averaging (antialiasing) mode that averages two or four pipes; a spatial composition (tiling) mode in which each pipe renders a predefined part of the display, selected by the Initial Tiling Mode, including a stereo mode with 24-bit images for each eye; one analog output of up to 200 MHz; a stereo-sync connector; an advanced csync and a genlock connector to the pipes; swap-ready connectors that synchronise the compositor's buffer swaps to the pipes' (four on InfinitePerformance); one USB type B up connector to the host and four type A down connectors to further compositors. A format chosen for the graphics board must have the same frame rate and total line count as the compositor's (p. 64). The pipe-to-compositor video is DVI, not a bus the host programs; the USB link is the register path the X module uses (above). The guides give no register, reset or byte-order information and no interrupt or DMA: the register names and defaults are known only from the compositor test program ([compositor-registers.md](compositor-registers.md)).

## Revisions

The probe and register read are byte-identical in the IP30 and IP35 kernels. Only 6.5.30 kernels were read: the 6.5.22 IP35 `odyssey.a` has the same probe: `odsy_ProbeCompositor` has the same instructions and constants as in 6.5.30, and the I2C helpers differ only in timing. The acknowledge poll delay is 50 microseconds there against 100 in 6.5.30 (still 400 polls), and the start-condition delays are 10 against 20, so a refused byte costs about 20 ms instead of 40 ms (**established**, both files disassembled). The 6.5.22 IP30 `odyssey.a` is held but was not disassembled: its `odsy_compositor.o` is 14260 bytes against 14292 in 6.5.30, so the same-probe reading for that build stays **inferred**. Releases between 6.5.22 and 6.5.30 and earlier than 6.5.22 were not compared. The two earlier IP30 builds held (VPro patches 4103 and 4104, whose release the discs do not state) have no compositor member and no compositor string, so they predate the compositor support and have no probe to compare (**established**, member lists and a string search of both archives).

- **Hardware editions named by the guides, established as the documents' statements.** The 2002 guide 007-4489-001 describes the scalable graphics compositor with one swap-ready connector, stereo sync and genlock, no USB connector, and the Initial Tiling Mode choices quadrants, horizontal stripe, vertical stripe and pixel average. The 2003 guide 007-4602-001 calls the unit "rev. B" and adds four per-pipe swap-ready connectors (IP SWAP READY 0 to 3), the USB type B up and four type A down connectors, and a Stereo tiling mode (two pipes, one per eye). The guides state nothing about registers, so which register or chip behaviour differs between the two editions is **unknown: no shipped software or published source depends on it**.
- **What software does with a version, established.** `cmp_flash` compares the version text of each image in the install's `VERSION` file with the record in the flash (`cmp_needs_replacing` at 0x100035c0: the first nine characters, same FPGA and configuration number) and rewrites the image on any difference, newer or older, though its usage text says it replaces only older images; `-F` skips the test ([compositor install files](../../software/firmware/compositor-files.md)). Which register or behaviour differs between image versions 1.2.2 and 1.0.0 is not stated anywhere: **unknown: no shipped software or published source depends on it**.
- **Nothing else reads a revision.** The probe reads only register `0x57` (port and type bits, above). The register tables have no revision register: `CTX_ID` has the single expected value `0x86b7` and the CCX table has none ([compositor-registers.md](compositor-registers.md)). The identity record's "REV NO" string is stored by `readCompositorNIC` in the diagnostic and, as far as the routines read, not tested (**inferred**). `hinv` prints the USB compositor with a fixed "revision 1.5" in its format string, not a value read from the board. Routes tried: the 6.5.30 kernel and X module reads, `sting`, `cmp_flash`, `hinv`, and the four held guides.

## What stays unknown

- What a board without a compositor returns on the wire (a refused address byte, a floating bus, or a stuck engine state), how long the real probe takes to give up, and which of its three transfers is the first to fail. A bus-level trace of a V12 without the option, or a published driver log of the probe result, would settle these.
- What register `0x57` holds in the bits no software tests on a fitted board; a read of a fitted board would settle it.
- What bit 5 of register 0 does, and what the timing, edge-table, phase-detector and vertical-reset fields do inside the chip. A register description of the chip or a trace of a fitted board would settle them.
- The pixel arithmetic inside the compositor beyond the published modes: what the averaging and tiling do bit for bit. Captures of a fitted unit's output for known inputs would settle it.
- Whether the compositor raises any interrupt or masters any DMA: none was found in the driver read (all transfers are I2C and poll the port status) and the four held guides (007-4489-001, 007-4602-001, -002 and -003, full text) mention neither, so **inferred** none of either. Absence in a user's guide is weak evidence, since the guides give no register-level description at all.
- Reset values: the table defaults in [compositor-registers.md](compositor-registers.md) are the values the diagnostic expects, and `TEST_ccx_reset` expects a `CHIC_CCX_RESET` to restore `CCX_ATPG_RAMP` to 0x47; that the defaults equal the chips' reset values is **inferred**. Reading the registers of a fitted board straight after power-on would settle it.

## Behaviour checklist

The register numbers and defaults are in [compositor-registers.md](compositor-registers.md); this page answers the behaviour questions.

| Section | Answer |
|---|---|
| register map | [register tables](compositor-registers.md#ccx-register-table-chip-address-bytes-0xaa--0xab), with the fields software writes in [how the X module drives it](#how-the-x-module-drives-it) |
| reset values | Unknown: the chips' own reset values; would be settled by reading a fitted board straight after power-on ([what stays unknown](#what-stays-unknown)) |
| bring-up sequence | [probe and bring-up](#probe-and-bring-up) and [how the X module drives it](#how-the-x-module-drives-it) |
| interrupts | None found, **inferred**: [what stays unknown](#what-stays-unknown) |
| DMA and descriptor formats | None found, **inferred**: [what stays unknown](#what-stays-unknown) |
| byte order | [register access on the wire](#where-it-sits-and-how-it-is-reached) (least significant byte first) |
| error behaviour | [probe and bring-up](#probe-and-bring-up) and [what real boards report](#what-real-boards-report) |
| timing and ordering | [probe and bring-up](#probe-and-bring-up) (poll counts and delays) and [how the X module drives it](#how-the-x-module-drives-it) (write order) |
| revision differences | Unknown: any register or behaviour difference between the two hardware editions or the two image versions; would be settled by a published register description of either edition ([revisions](#revisions)) |
| software expectations | [how the X module drives it](#how-the-x-module-drives-it) and [what gfxinfo prints](#what-gfxinfo-prints) |
| pixel formats and arithmetic | Unknown: the bit-level averaging and tiling arithmetic; would be settled by output captures of a fitted unit ([what the guides say](#what-the-published-users-guides-say)) |
| algorithms | The pixel-clock divider search in [how the X module drives it](#how-the-x-module-drives-it) |
| errata and driver workarounds | [probe and bring-up](#probe-and-bring-up) (the unreported failed read); no board erratum is known |
| board wiring | [where it sits and how it is reached](#where-it-sits-and-how-it-is-reached) and [what the guides say](#what-the-published-users-guides-say) (DVI, USB, swap-ready and genlock connectors) |

Checklist: complete

## Cold read

Last read at 1a154b6e46b8 on 2026-12-28: 8 gaps fixed, 8 hardware-only, 3 model approximations listed below. The model is `sgi-odyssey` (QEMU `sgi-origami` b9ee65669ee1, engine crate at iris fork 2ae6ead2513c). Fixed: the tile register pairs, register 0's bits, the timing load and kernel tiling sequences, the data order on the wire, the identification-read gate, the effect of a failed probe read, the direction of registers 0x5a and 0x5b, and the identity record's read limits.

Hardware-only:

- What a board with no compositor does on the wire.
- The bits of register 0x57 that no software tests.
- What bit 5 of register 0 and the timing, phase-detector and vertical-reset fields do inside the chip.
- The bit-level averaging and tiling arithmetic.
- The chips' reset values.
- Whether the compositor has an interrupt line or a bus-master path.
- Where the serial in the Onyx 350 `gfxinfo` record came from.
- What differs between the two hardware editions and the two image versions.

Model approximations:

- No compositor is fitted: a start with address byte `0xaa` or `0xab` is not acknowledged, which stands in for the unknown wire behaviour of an absent board.
- Every other address acknowledges and reads zero, including CTX (`0xac`), the CHIC controller (`0xd4`) and the identity store (`0x52`).
- No compositor register file or USB compositor device is modelled, so the identity record, the 0x5a and 0x5b identifiers, the tile windows and the output video have no model.
