<!-- generated from devices/display/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 3d76834f172bdaabe076606efa126423e3a5b317a88b3a60d1aa5cf3bbab488b -->

# VPro (Odyssey) display registers (publish-safe subset)

Display-half registers of the Odyssey board: colour map, line and frame tables, cursor, DAC, timing generator, genlock and the display-mode table.

Also searched as: display back end registers, PB&J registers, DBE, display FIFO addresses, colour lookup RAM, gamma table, video timing generator (VTG), hardware cursor, window-ID mode table, genlock registers.

This page is the register inventory of the [display page](README.md), which holds the behaviour checklist and the bring-up order. The host-interface, I2C, scan-out base, size and depth and clock-divider registers of the same address space are in [PB&J registers](../pbj/registers.md).

Access (established): the offset below is a 14-bit display address. A write is a header word and its data stored through the display FIFO port, with the header built as [FIFO_HDR](../pbj/registers.md#word-fifo_hdr). A read is a 32-bit load from the second half of the address's 8-byte slot in the board's display read window. The [PB&J notes](../pbj/README.md) give the port and window addresses. The kernel reads back only a few entries; that every entry reads back what was written is inferred.

Reset values: unknown for every entry. No shipped code reads one before writing it, and a read of each entry straight after a cold reset would settle them.

Cold read: last read at 5bfd274c56e6 on 2026-12-28, against the engine QEMU pins (iris 2ae6ead2513c, iris-odyssey). No software question is left open on this page. Left for hardware: every reset value; what the unnamed or unknown bits of the colour, cursor, data-path, mode-table and genlock words do; what each timing signal drives; the auxiliary control and colour-map unit registers; DAC comparator threshold and gain polarity; signed or unsigned cursor position; and whether a read returns every entry. Model approximations: a read returns the last word written for every entry, and the cursor entries answer in the first half of their slot where software reads other entries from the second; reset zeroes every entry; blanking (the timing-generator enable and initial-state words and the DAC blank bit) changes nothing on screen; the crosshair is drawn as full-raster lines, glyph 15 and plane values 1 and 2 as transparent, and a cursor on the second channel not at all; the DAC comparators switch at half scale; genlock status reads zero and ignores writes; a picture line is one whose timed entries raise the source-request signal.

Unit `display`, macro prefix `DISPLAY`.
Default source: odsy binary analysis of the shipped display driver.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| display_regs | register index |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `cmap` | 0x0 | w | 32 | 8192 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `line_table` | 0x2000 | w | 32 | 1024 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `frame_table` | 0x2400 | w | 32 | 128 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `vtg_ctl` | 0x2481 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `vtg_init_state` | 0x2482 | rw | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `vtg_chan_en` | 0x2483 | rw | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_image_a` | 0x2500 | w | 32 | 128 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_pos` | 0x2580 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_ctl` | 0x2581 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_colors` | 0x2590 | w | 32 | 15 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cursor_image_b` | 0x25c0 | w | 32 | 64 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `datapath_ctl` | 0x2600 | rw | 32 |  | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `dac_data` | 0x2601 | w | 32 |  | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `aux_ctl` | 0x2680 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `dac_ctl` | 0x26c0 | rw | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_sync_detect` | 0x27c0 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_sync_detect_level` | 0x27c1 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_pattern_hi_lo` | 0x27c2 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_pattern_hi_hi` | 0x27c3 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_pattern_lo_lo` | 0x27c4 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_pattern_lo_hi` | 0x27c5 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_phase_lo` | 0x27c6 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_phase_hi` | 0x27c7 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_hmask_lo` | 0x27c8 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_hmask_hi` | 0x27c9 | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_bp_clamp` | 0x27ca | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `gen_clocking` | 0x27cb | w | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `genlock_ctl` | 0x27cc | rw | 32 |  | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `genlock_status` | 0x27cd | r | 32 |  | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `mode_table` | 0x2900 | w | 32 | 40 | display_regs | unknown | established | odsy binary analysis of the shipped display driver |
| `cmap_unit_ctl` | 0x2929 | w | 32 |  | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |
| `cmap_override` | 0x292a | w | 32 | 3 | display_regs | unknown | inferred | odsy binary analysis of the shipped display driver |

### Register `cmap`

Colour map. One entry per register, indexed by the entry number in the
display FIFO header address. Each entry packs three 10-bit channels. The
software widens an 8-bit input channel c to 10 bits as (c << 2) | (c >>
6), repeating the top two bits. The map has 8192 entries: the published
diagnostic reference steps the red, green and blue index to 8191 and
calls that the maximum size, and the line table begins where the map
ends. No X visual declares more than 4096 entries. Bits 31:30 are never
set by any shipped writer; a read-back of an entry written with them set
would show whether they exist. The driver waits for the display FIFO to
drain before a textport write; the X server path loads runs of entries
as multi-word FIFO packets of the retrace-synchronised kind.

Array of 8192 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:30 | `top` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 29:20 | `r` | established |  | odsy binary analysis of the shipped display driver |  |
| 19:10 | `g` | established |  | odsy binary analysis of the shipped display driver |  |
| 9:0 | `b` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `line_table`

Video timing line table, up to 2048 16-bit entries, two per word with
the even entry in the low half. A line type is a run of entries ending
at the first entry with bit 15 set. Bits 14:8 of a timed entry are a
duration in pixel clocks. Bit 7 of a timed entry's low byte is clear
when an event entry follows it; the event takes no time. With that rule
every line type of the 71 shipped formats sums to its line total. Bits
6:0 of a timed entry's low byte are the levels of timing signals 14 to
20 and an event entry holds the other fourteen, signals 0 to 6 in bits
6:0 and 7 to 13 in bits 14:8, which apply from the start of the timed
entry before it. The signals are numbered and named in [the signal
table](README.md#which-signal-a-line-table-low-byte-bit-drives); what
the board does with each is unknown, and a capture of the video and
sync outputs while one table bit is changed would settle it. The
loader zeroes the whole table (1024 words) before it sends a new one.

Array of 1024 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `e1_end` | established |  | odsy binary analysis of the shipped display driver |  |
| 30:24 | `e1_duration` | inferred |  | odsy binary analysis of the shipped display driver | Duration of a timed second entry; signals 7 to 13 when it is an event. |
| 23:16 | `e1_levels` | inferred |  | odsy binary analysis of the shipped display driver | Signals 14 to 20 of a timed second entry, bit 7 clear if an event follows; signals 0 to 6 when it is an event. |
| 15 | `e0_end` | established |  | odsy binary analysis of the shipped display driver |  |
| 14:8 | `e0_duration` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 7:0 | `e0_levels` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `frame_table`

Video timing frame table, up to 256 16-bit entries, two per word like
the line table. Entries come in pairs: the position of a line type in
the line table (in 32-bit words) and how many consecutive lines use it.
The list ends with a (0, 0) pair. The counts of a timing add up to its
total lines per frame. The loader zeroes 128 words before it sends a new
table.

Array of 128 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `repeat` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 15:0 | `position` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `vtg_ctl`

Video timing generator control word. The loader writes 1 after the
clock is programmed, which holds the generator in reset while the tables
load, then the timing structure's control word (with 0x42 ORed in for an
external-sync timing). The structure's word is 0x1f0 in all 71 shipped
formats; the format rules put a frame-reset delay in bits 21:9, zero
there (inferred). The genlock handler clears and sets bit 1 here as
the lock state changes (set while locked, inferred from the handler's
two branches).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `locked` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `vtg_init_state`

Timing generator initial-state word, one bit per timing signal in the
numbering of [the signal table](README.md#which-signal-a-line-table-low-byte-bit-drives).
The driver reads it back once at start-up as its shadow and clears bit 5,
the DAC composite blank, to blank the screen. The loader writes the
timing structure's initial-state word here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `blank_gate` | established |  | odsy binary analysis of the shipped display driver | Signal 5, the DAC composite blank. |

### Register `vtg_chan_en`

Timing generator signal-enable word, one bit per timing signal; bits 0
to 20 are the 21 signals of [the signal table](README.md#which-signal-a-line-table-low-byte-bit-drives).
Blanking clears bits 5, 1 and 0 (DAC composite blank, monitor vertical
sync and monitor horizontal sync) in the driver's shadow and unblanking
sets them again; the timing load writes the structure's word with the
driver's own bit 5 kept. The built-in timing enables every signal but
number 6.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `blank_gate_5` | established |  | odsy binary analysis of the shipped display driver | DAC composite blank. |
| 1 | `blank_gate_1` | established |  | odsy binary analysis of the shipped display driver | Monitor vertical sync. |
| 0 | `blank_gate_0` | established |  | odsy binary analysis of the shipped display driver | Monitor horizontal or composite sync. |

### Register `cursor_image_a`

Cursor image block A, 128 words. A 32 by 32 cursor at 4 bits a pixel is
512 bytes, which is this block. Each pixel indexes the cursor colour
table; index 15 has no entry, and what it shows is unknown until a test
glyph is displayed on a board. A value k from 1 to 14 shows colour word k
and 0 shows word 0 where block B makes it visible (inferred). Pixel i of a
row, from the left, is nibble i mod 8 of word i div 8, from bit 0; a
hex dump of the words looks mirrored. The shipped driver names this
block the glyph plane and block B the alpha plane.

Array of 128 registers, stride 1.

### Register `cursor_pos`

Cursor position word: the cursor x minus the hotspot x in the high half
and y minus the hotspot y in the low half (read as signed 16-bit values:
inferred). The kernel sends it as a
display-FIFO record of type 3 when bit 2 of the cursor control word is
clear and type 7 when it is set ([cursor requests](README.md#kernel-cursor-request)).
Whether a type 7 update takes effect at once or at the next frame is
unknown; a capture of a cursor moved in mid-frame would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `x` | established |  | odsy binary analysis of the shipped display driver |  |
| 15:0 | `y` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `cursor_ctl`

Cursor control word, sent whole on every change. Start-up writes 0. The
firmware textport clears bits 4:2 and sets bits 1:0 (established).

Software use per bit, from a reading of the shipped X server module and
the kernel's display driver. That reading was not repeated for this entry,
so the grades are the reading's own:
- Bit 0: set in the word that shows the cursor and clear in the word that
  hides it, in both the X module and the kernel (usage established; that
  it is the display enable is inferred).
- Bit 1: kept by software as a "shown" flag. Hardware meaning unknown.
- Bit 2: set only for the X module's built-in crosshair cursor, and then the
  kernel tags its position records with header bit 30 (usage established;
  that it selects a hardware crosshair is inferred).
- Bit 3: no shipped writer sets it and the kernel's timing load clears it
  (meaning unknown; field-sequential enable is a name guess).
- Bit 4: set when one X screen spans two display channels. Hardware meaning
  unknown.
- Bit 5: marks the cursor on the second display channel (meaning inferred).
  The kernel sets it when it positions the cursor.
- Bits 31:30: set by the firmware, never by the X module or the kernel.
  Hardware meaning unknown.

Settled by reading the kernel's cursor replay code beside the X module
(display README, "Replay code"): every word the
software sends to the board has bit 1 clear (the kernel's own writes mask it
off, its request path forwards the X module's word, and the X module clears it
before each send), and the only bit 1 the code sets is in its own mirror of
the word after a send. So bit 0 is the enable
(inferred) and bit 1 is set by the firmware textport alone (meaning unknown).
The unknown bits would be settled by a published description of the word, or
by video output with each bit set alone.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `toggle` | inferred |  | odsy binary analysis of the shipped display driver | Second display channel. Named for the kernel's replay, which flips it between two sends. |
| 4 | `dual_head` | inferred |  | odsy binary analysis of the shipped display driver | Set for one screen on two channels; what the board does with it is unknown. |
| 3 | `field_seq` | unknown |  | odsy binary analysis of the shipped display driver | No shipped writer sets it. A field-sequential format shown with it set would settle it. |
| 2 | `crosshair` | inferred |  | odsy binary analysis of the shipped display driver | Hardware crosshair. Its extent, width and colour are unknown until captured on a board. |
| 1 | `bit1` | unknown |  | odsy binary analysis of the shipped display driver | Software's shown flag, cleared before every send; only the firmware sends it set. |
| 0 | `enable` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `cursor_colors`

Cursor colour table, 15 words for pixel values 0 to 14, in the colour-
map entry format. Software shifts an 8-bit value into the top eight bits
of each 10-bit field, leaving the low two bits zero. No shipped writer
sets bits 31:30.

Array of 15 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:30 | `top` | unknown |  | odsy binary analysis of the shipped display driver |  |
| 29:20 | `r` | established |  | odsy binary analysis of the shipped display driver |  |
| 19:10 | `g` | established |  | odsy binary analysis of the shipped display driver |  |
| 9:0 | `b` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `cursor_image_b`

Cursor image block B, 64 words: 2 bits a pixel, the alpha plane that
decides where the cursor shows. Alpha 3 is an opaque cursor pixel and 0
transparent (inferred from the one shipped arrow image). Alpha 1 and 2
have no known meaning; a test cursor using them on a board would settle
it. A row is two words, sixteen pixels each, the leftmost in bits 1:0.

Array of 64 registers, stride 1.

### Register `datapath_ctl`

Data-path control of the display chip. The timing load writes the
structure's word here and sets bit 7 when bit 6 of that word is set. The
blanking routine reads it back. The role is inferred from the order of
the driver's stores; the word is the format file's data-path control. Bit
6 is set in exactly the six stereo formats (stereo enable, inferred). Bit
meanings are unknown; a published display-chip register list would settle
them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | unknown |  | odsy binary analysis of the shipped display driver | Set by the loader whenever bit 6 is. |
| 6 | `bit6` | inferred |  | odsy binary analysis of the shipped display driver | Set in the stereo formats. |

### Register `dac_data`

DAC test input word, three 10-bit channels. No driver writes it; the field
diagnostic's analog-output test writes it with a monitor attached, then
reads the three comparator bits of the DAC control register: a channel at
full scale reads 0 and a channel at zero reads 1, whatever the other two
carry. Reading as the DAC's input is inferred from that test. Where the
comparators switch between those two inputs is unknown; intermediate
inputs on a board would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:22 | `g` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 21:12 | `b` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 11:2 | `r` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `aux_ctl`

Written once per timing load from a word of the timing structure that the
format files call their SM control; the field diagnostic's analog-output
test writes 0x00020000. What it controls is unknown; a published
display-chip register list would settle it.

### Register `dac_ctl`

DAC control. Blanking sets bit 0; the DAC-gain routine sets or clears
bit 1 with a read-modify-write; the timing load writes the structure's
DAC word. That bit 0 blanks is established by the routine; the polarity
of the gain bit is not known (the analog levels with it set and clear
would settle it), so its name is inferred. Bits 6:4 are the
red, green and blue comparator outputs the field diagnostic reads (the
published diagnostic reference names them as the comparator bits of this
register).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `comparator_b` | established |  | odsy binary analysis of the shipped display driver |  |
| 5 | `comparator_g` | established |  | odsy binary analysis of the shipped display driver |  |
| 4 | `comparator_r` | established |  | odsy binary analysis of the shipped display driver |  |
| 1 | `gain` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `blank` | established |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_sync_detect`

Genlock sync detector, first word. Written once per timing load from a word
of the timing structure; the packing is the one the shipped format compiler
uses, the roles are read from its variable names. Every shipped format has
bit 20:19 = 1, bit 0 = 0, and the pulse-skip byte at most 255.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `pulse_skip` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 23 | `first_pulse_level` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 22 | `enable_high_pulse` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 21 | `enable_low_pulse` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 20:19 | `sync_source` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 18:1 | `compare_tolerance` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `frame_detect` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_sync_detect_level`

Genlock detector level routing. Value 1 in every shipped format; the role is inferred from the compiler's name.

### Register `gen_pattern_hi_lo`

Genlock high-going sync pattern, low bits. The shipped value depends on
the format's scan type (one value for scan type 1, one for types 3 to 5,
two for two-field broadcast formats at 30 and 25 Hz); the values are in the
[genlock table](video-sync-hooks.md).

### Register `gen_pattern_hi_hi`

High bits of the high-going sync pattern: 0 except in the two-field broadcast formats.

### Register `gen_pattern_lo_lo`

Genlock low-going sync pattern, low bits; same scan-type grouping as the
high-going pattern, values in the same genlock table.

### Register `gen_pattern_lo_hi`

High bits of the low-going sync pattern: 0 except in the two-field broadcast formats.

### Register `gen_phase_lo`

Genlock phase detector, first word: the frame period in display-bus clocks
in bits 23:0 and the low byte of the line count that gains lock in bits
31:24. The line count is a percentage of the frame (40, 40, 25, 15 and 20
percent for scan types 1 to 5).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `lines_low` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 23:0 | `frame_period` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_phase_hi`

Genlock phase detector, second word. Every shipped format sets enable,
loses lock after 6 frames and gains it after 3.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `enable` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 9:7 | `frames_to_lose` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 6:4 | `frames_to_gain` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 3:0 | `lines_high` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_hmask_lo`

Genlock horizontal mask, first word: start (low byte), divider (0 in every
shipped format), line length in display-bus clocks and the edge select.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `start_low` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 23:16 | `divider` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 15:1 | `line_length` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `edge` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_hmask_hi`

Genlock horizontal mask, second word: width (three horizontal sync times) and the high bits of the start.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:7 | `width` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 6:0 | `start_high` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_bp_clamp`

Genlock back-porch clamp: delay of one horizontal sync time, width 0 and edge 1 in every shipped format.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:16 | `width` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 15:1 | `delay` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `edge` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `gen_clocking`

Genlock clocking and horizontal-rate divide; 0 in every shipped format.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:2 | `hrate_div` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 1:0 | `clocking` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `genlock_ctl`

Genlock control. A change of lock raises the flags interrupt
([genlock interrupt](video-sync-hooks.md)).
The timing load writes the structure's word here after
enabling the genlock interrupt source, and the genlock handler continues
only when bit 6 is set, which reads as a genlock-enabled flag (inferred).
While the clock is being reprogrammed
the word is held at 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `test` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 6 | `enabled` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 5:4 | `source_select` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 3:2 | `mux_b` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 1:0 | `mux_a` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `genlock_status`

Genlock status, read only. The handler returns if bit 0 is clear. Bit 1
selects the branch that reprograms the clock part: set takes the "lost"
branch, clear the "got" one. With bit 0 clear the handler logs an invalid
generator state, hence the name valid (inferred). Whether bit 1 is more
than the lost indication the handler takes it for is unknown; a published
description of the genlock block would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `lost` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 0 | `valid` | inferred |  | odsy binary analysis of the shipped display driver |  |

### Register `mode_table`

Display-mode table: one mode word per display id. The kernel's start-up
writes 40 words, ids 0 to 39 (32 main, 8 overlay); the X module's tables
carry ids 0 to 23 and 32 to 36, and a guest program wrote id 37, so the
upper bound beyond 39 is unknown (a published register list would settle
it). The id comes per pixel from the window-id buffer: the main id is bits
7:3 of the id byte and the overlay id bits 2:0
([id plane writes](../buzz/software-expectations.md#id-plane-writes-and-copies)).
A colour-map group g is the 256 lookup entries from g x 256; a 12-bit
colour-index mode uses group 0 and the 4096 entries from it. Type-7 (retrace-
synchronised) FIFO writes. Ids below 32 are the window ids that double-
buffer; bit 30 of the caller's mode is a software buffer flag the kernel
strips before the write. For ids below 32 the colour-map group is bits
8:4, for ids from 32 up it is bits 7:3, and bit 0 of an overlay-range word reads as the overlay enable (inferred from the one guest
program that writes them, where it is set; no board read shows it). Bit 1
of an overlay word is set by the X module for every layer but one and is
read as opaque (inferred); overlay pixel 0 is transparent (inferred). Bits 12:9 are a four-bit display
format: 0xc, 0xb, 0xa, 0x9 and 0x6 are RGB at 4, 5, 8, 10 and 12 bits a
channel, 0xf and 0x8 are 8-bit colour index and 0xe, 0x3 and 0x7 12-bit
colour index. The codes are established as values and their mapping to
width is inferred from which visual each table row serves. Bits 24:13
are four 3-bit groups placing the colour in the board pixel (inferred):
from the top, the pixel size in 8-byte units, the colour field size in
2-byte units, and the offsets of buffer 0's and buffer 1's fields in
2-byte units. Bits 3:0 are 6 on single-buffered TrueColor modes, 7 on the
double-buffered ones, 1 on ids 14 to 17 and 0 elsewhere.
Colour-map
group 26 appears on every TrueColor mode and is read as the gamma map. A
published driver sets two bits among 31:25 (bits 31 and 28) in the one
word it writes to all entries; no shipped mode word has either set. What
those bits, bits 3:0 and the 8-bit and 12-bit index code variants do is
unknown; scan-out of a known image on a board with each changed would
settle it.

Array of 40 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:25 | `top` | unknown |  | odsy binary analysis of the shipped display driver | Set in part by one public driver only. |
| 24:13 | `layout` | inferred |  | odsy binary analysis of the shipped display driver |  |
| 12:9 | `pixel_format` | inferred | ci12_b=3, rgb12=6, ci12_c=7, ci8_b=8, rgb10=9, rgb8=10, rgb5=11, rgb4=12, ci12_a=14, ci8_a=15 | odsy binary analysis of the shipped display driver |  |
| 8:4 | `cmap_group` | established | gamma=26 | odsy binary analysis of the shipped display driver |  |
| 3:0 | `low_code` | unknown |  | odsy binary analysis of the shipped display driver | Values as listed above; meaning unknown. |

### Register `cmap_unit_ctl`

Colour-map unit configuration (the name is inferred from its position
after the mode table). Start-up writes 0; the timing load stores the
format's field-sequential flag, as it does to
[scan_cfg_c](../pbj/registers.md#register-scan_cfg_c). What it controls is
unknown; a published display-chip register list would settle it.

### Register `cmap_override`

Three words start-up zeroes. That they are the colour-map unit's red,
green and blue overrides is inferred from store order alone; a published
register list would settle what they do.

Array of 3 registers, stride 1.

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `cmap` | 0x3ff80000 | example | r=1023, g=512, b=0, top=0 |
| `cursor_pos` | 0x640032 | example | x=100, y=50 |
| `mode_table` | 0x4b59a6 | vector | low_code=6, cmap_group=26, pixel_format=12, layout=602 |
| `mode_table` | 0x4b5f00 | vector | low_code=0, cmap_group=16, pixel_format=15, layout=602 |
| `mode_table` | 0x5213a6 | vector | low_code=6, cmap_group=26, pixel_format=9, layout=656 |
| `mode_table` | 0x521590 | vector | low_code=0, cmap_group=25, pixel_format=10, layout=656 |
| `mode_table` | 0x600da6 | vector | low_code=6, cmap_group=26, pixel_format=6, layout=768 |
| `mode_table` | 0x9659a7 | vector | low_code=7, cmap_group=26, pixel_format=12, layout=1202 |
