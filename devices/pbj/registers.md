<!-- generated from devices/pbj/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 c05eb624f8b1d8d30b2c79e40bc2d1ed2fc84119256e30232263884553e746db -->

# VPro (Odyssey) PB&J display back end (publish-safe subset)

Host-interface, I2C and scan-out buffer registers of PB&J, the display
back-end chip of the VPro (Odyssey) board, and the header word that frames
a display FIFO write. Also searched as: PBJ, pixel blaster and jammer, DBE,
display back end, display FIFO, read window, version register.

Registers are written through the display FIFO, the board window port
`BOARD_DISPLAY_FIFO_PORT` of the
[board registers](../board/registers.md), with the `FIFO_HDR` word below.
The register at display address a reads back through the read window, which
starts 0x220000 into the board window: 8-byte slot a, value in the second
word. The I2C words are read at the first word of their slot.
The colour map, line and frame tables, timing generator, cursor, DAC, data
path, genlock and display modes are in the
[display registers](../display/registers.md). Interrupts, DMA, byte order
and the rest of the behaviour are in the
[PB&J checklist](README.md#behaviour-checklist).

Reset values of the registers here are unknown: shipped software writes
each one before reading it, apart from the read-only `id` and the I2C
status words. A read straight after power-on would settle them. Names
credited to "the library" are those of the standalone Odyssey library in the
IRIX source.

Cold read: last read at 5f90555c on 2026-12-28 against QEMU `sgi-origami`
b9ee65669ee1 and its engine at iris fork 2ae6ead2513c: 9 gaps fixed, 8
left unknown, 6 model approximations. Left unknown, because only a board
or a source nobody holds would answer: reset values; which of `hif_ctl`
bits 7 and 8, and of 5 and 9, is which enable; the option-in detect bit of
`id`; the bit that holds PB&J in reset in `dcb_ctl`; what a zero scan-out
width or height does; what the board does with the interlace, dual-head and
field-sequential words; when the I2C busy and done bits change within a
byte; and which board reports PB&J version 0. Model approximations:

- A type-7 write takes effect at once, with no wait for retrace.
- The `hif_ctl` and `dcb_ctl` words are stored only: neither reset bit
  clears anything.
- The read window returns the last word written, and every entry resets to 0.
- `id` reads version 1 and bit 10 clear, so the option probe runs.
- I2C status reads busy always and done once any command is nonzero, only
  the compositor's two address bytes go unacknowledged, and the line levels
  read 0 ([i2c-controller.md](i2c-controller.md#cold-read)).
- A zero written to `scan_width` or `scan_height` is ignored and the
  picture stays.

Unit `pbj`, macro prefix `PBJ`.
Default source: odsy binary analysis of the shipped display driver.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| pbj_regs | register index |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `hif_ctl` | 0x2700 | rw | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `id` | 0x2701 | r | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `i2c_opt_ctl` | 0x2740 | rw | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `i2c_opt_data` | 0x2741 | r | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `i2c_main_ctl` | 0x2780 | rw | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `i2c_main_data` | 0x2781 | r | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `fb_base_b` | 0x2800 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `fb_base_a` | 0x2801 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `scan_width` | 0x2802 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `scan_height` | 0x2803 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `scan_cfg_a` | 0x2804 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `scan_cfg_b` | 0x2805 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `scan_cfg_c` | 0x2806 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `fb_pitch` | 0x2807 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `fb_depth` | 0x2809 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `dcb_ctl` | 0x2b00 | w | 32 |  | pbj_regs | unknown | established | odsy binary analysis of the shipped display driver |

### Register `hif_ctl`

Host-interface control of the display chip (the library's
`PBJ_HIF_control`). The timing load reads it, puts bits 2:0 of timing word
212 in bits 14:12 and of word 216 in bits 17:15, and writes it twice: with
bit 18 clear before the clock is programmed, holding PB&J in soft reset,
and with bit 18 set after a 100 ms wait. Start-up writes 0x0006d3e0 (both
selects 5, bit 18 set, bits 9:5 set), a driver value and not a reset value.

The library's start-up sets, besides the reset release and the two selects,
five enables: oscillator, main I2C port power, main port, option port and
swap on vertical interrupt. Five bits, 9:5, are left in the start value, so
they are those five (inferred from the count). Bit 6 reads as the option
port enable and bits 7 and 8 as the two main-port ones, from the monitor
probe (inferred); which of 7 and 8 is power, and which of 5 and 9 is the
oscillator, is unknown. The library's register header would settle it.

The main port is clocked from bits 17:15 and the option port from bits 14:12
(inferred; the reasoning and the code-to-divider table are in
[i2c-controller.md](i2c-controller.md#clock-divider)).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `clock_run` | established |  | odsy binary analysis of the shipped display driver | Soft reset, active low: 0 holds PB&J in reset (the library's `pbj_soft_reset_n`). |
| 17:15 | `clock_sel_b` | established |  | odsy binary analysis of the shipped display driver | Clock select from timing word 216. |
| 14:12 | `clock_sel_a` | established |  | odsy binary analysis of the shipped display driver | Clock select from timing word 212. |
| 11:0 | `low_bits` | unknown |  | odsy binary analysis of the shipped display driver | Bits 9:5 are the five enables described above; bits 11:10 and 4:0 are written 0 at start-up and their use is unknown. |

### Register `id`

Identification and status word, the library's `PBJ_HIF_status` (inferred:
the library takes the PB&J revision from that register, the kernel takes it
from bits 2:0 here). Bits 2:0 are the chip version the board information
block reports; published boards print 1 and one prints 0
([version register on real boards](README.md#version-register-on-real-boards)).
The library also reads two active-low option-detect bits from it, option out
and option in. The kernel skips its option-card probe when bit 10 is set, so
bit 10 reads as option-out detect, set meaning no option board (inferred).
The position of option-in detect is unknown; the library's register header,
or a build that carries its two-BUZZ check, would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `no_option` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 2:0 | `version` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `i2c_opt_ctl`

Two-wire master control, option port (port 1; the first of the port's two
registers, the second is the status word). The driver keeps a shadow
word, changes bits in it and writes the whole word to the display FIFO
as a type-3 header for this register plus the shadow; it reads the register
back through the read window (first word of the slot, not the second) only
to refresh the shadow before a transfer. A transfer is a write of
this word with bit 9 set, plus the data byte in bits 7:0, bit 12 for
a byte sent as master, bit 8 for a start condition, bit 11 for a stop
condition. The clock rate is not here: the timing load puts a three-bit
divider code in each of two clock-select fields of `hif_ctl`; which
field clocks which port is not shown by the driver. Sequence: [i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24:18 | `slave_addr` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 17 | `slave_en` | established |  | odsy binary analysis of the shipped display driver |  |
| 16 | `scl_out` | inferred |  | odsy binary analysis of the shipped display driver | Clock line level driven by software, toggled by the bus recovery. |
| 15 | `sda_out` | inferred |  | odsy binary analysis of the shipped display driver | Data line level driven by software, used by the bus recovery. |
| 14 | `force_idle` | established |  | odsy binary analysis of the shipped display driver |  |
| 13 | `force_stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 12 | `send` | established |  | odsy binary analysis of the shipped display driver |  |
| 11 | `stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 10 | `nack` | established |  | odsy binary analysis of the shipped display driver |  |
| 9 | `xfer` | established |  | odsy binary analysis of the shipped display driver |  |
| 8 | `start` | established |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `data` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `i2c_opt_data`

Two-wire master status, option port. Read only through the window; the
driver copies it into a shadow word and tests bits of the shadow. Bit 9
(transfer done) is polled after every byte, bit 8 holds the acknowledge
bit of the last byte sent (set: not acknowledged), bit 22 is the bus
busy flag, set after a start and clear after a stop, and bits 13:10 are a state field
that reads 0 or 10 when the controller is idle. Low byte: the byte last received. Sequence:
[i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `next_slave` | established |  | odsy binary analysis of the shipped display driver |  |
| 27:24 | `cur_slave` | established |  | odsy binary analysis of the shipped display driver |  |
| 23 | `abnormal_stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 22 | `busy` | established |  | odsy binary analysis of the shipped display driver |  |
| 21 | `err_21` | established |  | odsy binary analysis of the shipped display driver |  |
| 20 | `err_20` | established |  | odsy binary analysis of the shipped display driver |  |
| 19 | `scl_in` | established |  | odsy binary analysis of the shipped display driver |  |
| 18 | `sda_in` | established |  | odsy binary analysis of the shipped display driver |  |
| 17:14 | `next_state` | established |  | odsy binary analysis of the shipped display driver |  |
| 13:10 | `state` | established |  | odsy binary analysis of the shipped display driver |  |
| 9 | `done` | established |  | odsy binary analysis of the shipped display driver |  |
| 8 | `nack` | established |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `rx_data` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `i2c_main_ctl`

Two-wire master control, main port (port 0; the first of the port's two
registers, the second is the status word). The driver keeps a shadow
word, changes bits in it and writes the whole word to the display FIFO
as a type-3 header for this register plus the shadow; it reads the register
back through the read window (first word of the slot, not the second) only
to refresh the shadow before a transfer. A transfer is a write of
this word with bit 9 set, plus the data byte in bits 7:0, bit 12 for
a byte sent as master, bit 8 for a start condition, bit 11 for a stop
condition. The clock rate is not here: the timing load puts a three-bit
divider code in each of two clock-select fields of `hif_ctl`; which
field clocks which port is not shown by the driver. Sequence: [i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24:18 | `slave_addr` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 17 | `slave_en` | established |  | odsy binary analysis of the shipped display driver |  |
| 16 | `scl_out` | inferred |  | odsy binary analysis of the shipped display driver | Clock line level driven by software, toggled by the bus recovery. |
| 15 | `sda_out` | inferred |  | odsy binary analysis of the shipped display driver | Data line level driven by software, used by the bus recovery. |
| 14 | `force_idle` | established |  | odsy binary analysis of the shipped display driver |  |
| 13 | `force_stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 12 | `send` | established |  | odsy binary analysis of the shipped display driver |  |
| 11 | `stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 10 | `nack` | established |  | odsy binary analysis of the shipped display driver |  |
| 9 | `xfer` | established |  | odsy binary analysis of the shipped display driver |  |
| 8 | `start` | established |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `data` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `i2c_main_data`

Two-wire master status, main port. Read only through the window; the
driver copies it into a shadow word and tests bits of the shadow. Bit 9
(transfer done) is polled after every byte, bit 8 holds the acknowledge
bit of the last byte sent (set: not acknowledged), bit 22 is the bus
busy flag, set after a start and clear after a stop, and bits 13:10 are a state field
that reads 0 or 10 when the controller is idle. Low byte: the byte last received. Sequence:
[i2c-controller.md](i2c-controller.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `next_slave` | established |  | odsy binary analysis of the shipped display driver |  |
| 27:24 | `cur_slave` | established |  | odsy binary analysis of the shipped display driver |  |
| 23 | `abnormal_stop` | established |  | odsy binary analysis of the shipped display driver |  |
| 22 | `busy` | established |  | odsy binary analysis of the shipped display driver |  |
| 21 | `err_21` | established |  | odsy binary analysis of the shipped display driver |  |
| 20 | `err_20` | established |  | odsy binary analysis of the shipped display driver |  |
| 19 | `scl_in` | established |  | odsy binary analysis of the shipped display driver |  |
| 18 | `sda_in` | established |  | odsy binary analysis of the shipped display driver |  |
| 17:14 | `next_state` | established |  | odsy binary analysis of the shipped display driver |  |
| 13:10 | `state` | established |  | odsy binary analysis of the shipped display driver |  |
| 9 | `done` | established |  | odsy binary analysis of the shipped display driver |  |
| 8 | `nack` | established |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `rx_data` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `fb_base_b`

Base of the window-ID and overlay buffer (the library's
`DMA_ovlyWidBaseAddr`), in 16-byte units of board memory. The frame-buffer
set-up rounds the region start up to a multiple of four 8 KB units and
writes that count shifted left 9.

### Register `fb_base_a`

Base of the colour frame buffer (the library's `DMA_pixelBaseAddr`), same
encoding as the window-ID and overlay base.

### Register `scan_width`

Scan-out width in pixels (the library's `DMA_widthPixels`; matched by the
order of the set-up writes). The frame-buffer set-up writes 0, start-up 0 or
1280, and the timing load the structure's width, doubled for a dual-head
format with the dual-channel option. What the board shows while it is 0 is
unknown; a video capture would settle it.

### Register `scan_height`

Scan-out height (the library's `DMA_heightPixels`): 0, 1024 at start-up, or
the timing structure's frame-buffer height.

### Register `scan_cfg_a`

Interlace mode (the library's `DMA_interlaceMode`): bits 1:0 of timing word
200, written by the timing load. What the board does with it is unknown.

### Register `scan_cfg_b`

Dual-head mode (the library's `DMA_dualHeadMode`). The kernel writes its
second-channel flag, 1 when bit 4 of timing word 200 is set and the
dual-channel option is fitted, else 0. What the board does with it is
unknown.

### Register `scan_cfg_c`

Field-sequential mode (the library's `DMA_fldSeqMode`): bit 5 of timing word
200, so 0 or 0x20. What the board does with it is unknown.

### Register `fb_pitch`

Scan-out pitch (the library's `DMA_stride`): the frame-buffer width in
16-pixel tiles, rounded up to an even count. Both buffers share it.

### Register `fb_depth`

Size of one frame-buffer pixel on the board (the library's `DMA_fb_depth`):
code 2, 3 or 4 for 8, 16 or 32 bytes. The enum names count bytes, not bits.
A board pixel holds colour, depth and stencil, so this is not the visual's
depth. The field width is not known; three bits is the least that holds the
codes, so the range is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `code` | inferred | bpp8=2, bpp16=3, bpp32=4 | odsy binary analysis of the shipped display driver |  |

### Register `dcb_ctl`

The library's `buzz_HIF_config`: BUZZ's control of the link to PB&J, reached
through the display FIFO. Bits 2:0 are the display control bus clock code;
the timing load writes bits 2:0 of timing word 208, and the format compiler's
rule is a divisor of 8 x 2^n. A further bit holds PB&J in reset: the
library's board reset sets it with clock code 1, waits 1 us, clears it and
waits 1 us. That bit's position is unknown: no shipped kernel or boot PROM
write sets it, and the library's register header would settle it. Start-up
writes 0 five times. The library writes reset released and divide by 8 in
the same five places, so both encode as 0 (inferred). It repeats the write
because the display chip takes writes only some board clocks after
reset is released. Nothing reads it back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `dcb_clock` | established |  | odsy binary analysis of the shipped display driver | Clock divider code, the library's `dcb_clk_mod`. |

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `FIFO_HDR` | 32 | established | odsy binary analysis of the shipped display driver |

### Word `FIFO_HDR`

A write is a header word followed by COUNT data words that go to
consecutive register addresses. The kernel normally sends the header and
one data word together as one 64-bit store, header in the high half, and
it pairs any two consecutive words into one doubleword wherever a header
falls, so a decoder must treat the stream as a run of 32-bit words and
not as aligned pairs. established.

The driver waits until the level is at or below 24 minus the entries it
needs, which reads as a 24-doubleword FIFO (inferred; no binary names the
depth). The level is a 7-bit field of a graphics-ASIC register.
established. How deep the hardware really is: unknown (the board page's
display-FIFO fill-wait entry says what would settle it).

Type. Only 3 and 7 are ever sent. Type 7 is used for the display-mode
words, the cursor control word, X server colour-map loads and the cursor
position when cursor control bit 2 is set; type 3 for everything the
kernel loads at start-up or mode set and for the textport colour map.
established as uses. So type 3
is read as apply at once and type 7 as apply at the next vertical blank,
inferred from the pairing of uses. Bits 29:28 are set in both types and
are a per-chip target select, one bit each for the two ASICs of
a two-ASIC board (inferred from the name "all" in that driver). Bit 31
is never set. What the part does with a type nibble no software sends:
unknown.

Read-back. Each register address has an eight-byte slot in the window;
the value is in the second 32-bit word of the slot (the I2C routines
read the first word; whether the board returns the value in both halves
is unknown). The window returns what the FIFO last wrote at that
address. A read does not wait for earlier FIFO writes (inferred); the
driver reads only after the FIFO has drained.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `type` | established | now=3, synced=7 | odsy binary analysis of the shipped display driver |  |
| 27:14 | `address` | established |  | odsy binary analysis of the shipped display driver |  |
| 13:0 | `count` | established |  | odsy binary analysis of the shipped display driver |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ADDR_BITS` | 0xe | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_DPA_CONTROL` | 0x5 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_DPA_OFFSET` | 0x4 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_FEEDBACK_DIV0` | 0x2 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_FEEDBACK_DIV1` | 0x3 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_INPUT_CONTROL` | 0x0 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_LOOP_CONTROL` | 0x1 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_OSC_DIV` | 0x7 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_A_REG_OUTPUT_ENABLE` | 0x6 | established | odsy binary analysis of the shipped display driver |  |
| `CLOCK_I2C_ADDR_A` | 0x26 | established | odsy binary analysis of the shipped display driver | variant <= 0 |
| `CLOCK_I2C_ADDR_B` | 0x58 | established | odsy binary analysis of the shipped display driver | variant > 0 |
| `CLOCK_WRITE_COUNT` | 0x8 | established | odsy binary analysis of the shipped display driver |  |
| `FIFO_DEPTH_DWORDS` | 0x18 | inferred | odsy binary analysis of the shipped display driver |  |
| `READ_SLOT_BYTES` | 0x8 | established | odsy binary analysis of the shipped display driver |  |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `hif_ctl` | 0x6d3e0 | vector | clock_run=1, clock_sel_b=5, clock_sel_a=5, low_bits=992 |
| `FIFO_HDR` | 0x38000400 | vector | count=1024, address=8192, type=3 |
| `FIFO_HDR` | 0x39000080 | vector | count=128, address=9216, type=3 |
| `FIFO_HDR` | 0x39400080 | vector | count=128, address=9472, type=3 |
| `FIFO_HDR` | 0x39600001 | vector | count=1, address=9600, type=3 |
| `FIFO_HDR` | 0x3964000f | vector | count=15, address=9616, type=3 |
| `FIFO_HDR` | 0x39700040 | vector | count=64, address=9664, type=3 |
| `FIFO_HDR` | 0x39b00001 | vector | count=1, address=9920, type=3 |
| `FIFO_HDR` | 0x70000001 | example | count=1, address=0, type=7 |
| `FIFO_HDR` | 0x79600001 | vector | count=1, address=9600, type=7 |
| `FIFO_HDR` | 0x79604001 | vector | count=1, address=9601, type=7 |
