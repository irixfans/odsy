# A fresh context: what the kernel replays at first switch-in, and the save record

Release IRIX 6.5.30m, IP30 and IP35 `odsy_ctxsw.o` and `odsy_ddrn.o`, and the N32 `libGLcore.so` of 6.5.30m (`__glOdysseyInitDefaultValues`, `__glOdysseyValidateHardware`). Labels: **established** (whole routine read), **inferred** (including probe runs under `retools/tools/odsy/glcore_probe.py`, which show what the shipped code stores and say nothing about the board), **unknown**. The three labels are those of [AGENTS.md](../../AGENTS.md). The context-switch protocol itself is in [README.md](README.md) sections 4 and 7; this page adds the decision the kernel makes at the first switch-in and the start-up stream of the library. Written for a driver author who wants to start a context without IRIX's full replay.

Also searched as: new context, first context, context creation, initial or default state, context slot and context id, context select (block 0x050), context switch-in, `gf_OdsyPcxSwap`, `gf_OdsyCreateDDRN`, `odsyResetHwShadow`, `__glOdysseyInitDefaultValues`, context-save record and save area, hardware shadow, VPro and Odyssey.

## The kernel's decision in `gf_OdsyPcxSwap`

**established**, read from the IP30 disassembly (`software/kernel/ip30/disasm/odsy_ctxsw/`); the IP35 routine takes the same branches and builds the same select operand (`software/kernel/ip35/disasm/odsy_ctxsw/`):

1. A board teardown word (record +816) that is set ends the call with -1.
2. With an outgoing context, the kernel stores the save doorbell (`(7 << 40) | (incoming slot << 16) | 1`) at +0x118000 and waits up to 1500 ticks for the outgoing record's word at +2300 to turn nonzero. It then takes the context off the board: `0x00010444` with 0 if a primitive was open, `0x00010443` with 250, `0x00010046` twice, and a select of slot 127 (`0x00010850` with `0x0007f00f` and 0) ([partial-command-recovery.md](../../software/kernel/partial-command-recovery.md#switch-out)).
3. It announces the incoming context's record to the board (physical address halves to +0x4004 and +0x400c), calls `odsyMMvalidatePcxSwap`, and calls `gf_OdsyValidateClip` when the client's flag word has bit 1 set.
4. **The replay is not unconditional.** It runs `odsyRestoreXform`, `odsyRestoreRaster`, `odsyRestoreGfe` and `odsyRestartContext`, in that order, when the incoming context's word at +564 is zero, or when the board's current slot (record +820) is 127 or 0. Otherwise it sends only the select sequence: `0x00010850` with operands `(slot << 12) | 0xf` and 0, `0x00014400` with 0, `0x00014001`, then the class-0 words 0x740 = 0x1ed and 0x741 = 0. The outgoing record's address does not reach the operand: the register that held it is reloaded with `0x0007f00f` on the save path, and the mask `0xfffffffffff80fff` leaves only 0xf of that (IP30 `0x630` and `0x81c`).
5. Afterwards it clears +564. Unless the incoming slot is 0, it makes it the board's current slot (record +820), and clears the previous slot's word at +11060 of its hardware state if the previous slot was a different one other than 127.

The current slot is 127 after `gf_OdsyStart`, and `gf_OdsyDestroyDDRN` sets it to 0 when the context it destroys is the current one, so both force a full replay. The word at +564 is 1 when the context's node is created (`gf_OdsyCreateDDRN` in `odsy_ddrn.o`, which also picks the first free slot from 0 to 126, allocates the record and writes its defaults). So:

- **established.** A new context's first switch-in sends only the select sequence when another slot is current, and the full replay when the current slot is 127 or 0. The replay reads the context's hardware-state words and the [save record](#the-save-record) as creation left it.
- **inferred.** The flag means "nothing to restore": the node has nothing saved yet, and the library then sends its own full state through the window (below). Every later switch-in replays the whole state, so IRIX expects nothing to survive in a board slot; after a select-only switch-in the board most plausibly still holds the previous context's register values until the library overwrites them.
- **unknown.** Whether selecting a slot loads anything from board memory, and what a never-used slot holds. No shipped path reads it back. **Would settle it:** a saved record read after a select of a never-used slot, or a description of the context memory.

## What the library sends for a fresh context (the minimal state a context needs in practice)

The kernel never builds a context's state; the library does, and the kernel's replay copies what the library's shadow holds. For a context that has just been created the library's own protocol is therefore the shipped minimal state. **inferred**, from a probe run of `__glOdysseyInitDefaultValues` (0x0d969ac0), then reading `__glOdysseyValidateHardware` (0x0d968180, with all dirty bits set, 1747 words):

**Direct stores, in order (25 words).** Sequencer register 0x2e = 0x380 (`0x2e008380`); registers 0x22 to 0x25 = 0, 2, 0xa, 0xe in RGBA mode and 1, 3, 0xb, 0xf in colour-index mode (`0x22008000` ... `0x25008000` plus the value; the same pairs the textport and X module send, [opengl/opengl.md](../../software/opengl/opengl.md)); registers 0x29, 0x2a, 0x2c = 0 (replaced when a program is chosen, [ucode/buzz_isa.md](../../software/ucode/buzz_isa.md) "Programs, entries and dispatch"); register 0x35 = 0; register 0x34 = 0; block 0x04c (`0x0001044c`) = 0; block 0x007 (`0x00010407`) = 0; block 0x250 (`0x00011a50`) with six operands 0, 0x800, 0, 0x800, 0xffffff, 0xfffa00. Fields: the register roles are [ucode/buzz_isa.md](../../software/ucode/buzz_isa.md); what blocks 0x04c, 0x007 and 0x250 set is **unknown**: the library sends them and the kernel replays them, and nothing reads a result ([words.md](words.md)); a description of the blocks or a board trace would settle it.

**Defaults left in the shadow, sent by the first validate (the routine raises dirty bits 0x2000, 0x4000, 0x8000, 0x10000, 0x20000 and 0x800000).** Block 0x047 six zeros; block 0x013 (LOD) 0, 0, 0x3100, 0xf00 (bias 0, minimum -15, maximum +15 in the format of [tokens.md](tokens.md)); block 0x03e three zeros; block 0x01c (fragment light model) 0, 0x01000aaa, 0x2aa; the post-filter mode words 0x8ce8 = 3 and 0x8be4 = 3 with zero operands, which select block 0x03d (two operands) and block 0x03a (four operands, [tokens.md](tokens.md) and `odsyRestoreRaster`); then the tables and other blocks as listed next.

**The complete validate, in order, and which are state a replay needs.** From the probe run with every dirty bit set and every context word 0xffffffff (the operand values are then meaningless; the list is the order and operand counts of the shipped code), settle groups omitted, `block/operands`:

`0x004/1  0x005/1  [0x041/2 0x04b/8 0x040/2 0x017/4]  0x016/7  0x021/3  0x01a/6  0x01b/5  0x047/6  0x013/4  0x220 to 0x24f as 48 blocks of 16  0x03e/3  0x280 to 0x2bf as 64 blocks of 3  0x006/1  0x018/0  0x01f/1  0x04a/2  0x052/1  0x01d/2  0x01c/3  0x200 to 0x20f and 0x210 to 0x21f interleaved as 32 blocks of 16  0x051/1  0x015/1`

**inferred** for the order and counts of this run. The post-filter blocks 0x028 to 0x02b, 0x030 to 0x033, 0x038, 0x03a, 0x03b and 0x03d ([tokens.md](tokens.md)) did not appear: their gate depends on the mode words (0x8ce8, 0x8be4) and a comparison the zeroed-and-ones fill does not satisfy. The kernel's own replay sends the same list plus those, 0x043/0x046/0x019 settle words and 0x023, 0x053, 0x048, 0x03f, 0x04e and 0x04f ([driver-functions.md](../../software/kernel/driver-functions.md) `odsyRestoreRaster`), which the library sends from other routines (clear, stipple, image paths).

**inferred, what a driver may drop.** Everything marked "only when dirty" is sent by the library only after a setter raised its bit, so a first draw needs only the blocks of the state it uses plus the direct stores above; the blocks the first primitive reads and has no default for are the ones the board's reset value covers, which is **unknown** (a readback of those registers after reset, before any context is bound, would settle it). The always-safe set is the whole list above, once.

## The save record

The record is 16 KB, kernel-allocated and zeroed when the node is created (`odsy_ddrn.o`, `kmem_zalloc` of 16384 bytes at node offset 192, mapped into the process by `odsyMapPages`).

**established.** Creation then fills in defaults, on both IP30 and IP35 (`gf_OdsyCreateDDRN`, which calls `odsyResetHwShadow`):

- +128 = 15 (no open primitive), +176 = 65, +188 = 0 (no partial command).
- A default attribute word every 16 bytes from 256 to 560, and default headers in the four saved packets at 576 to 624 (the colour-index, colour, texture-coordinate and edge words). The values are those of the [attribute word defaults](README.md#attribute-word-defaults-odsyresethwshadow); every operand stays zero.
- The word at offset 124 of the glGet table (record offset 2428: the table starts at the cache-line offset held in register 0x4014, 18 lines) = 1.

The board writes the record on a save request, **inferred** ([README.md](README.md) section 4). Offsets the kernel reads, **established**, from [README.md](README.md) section 4, [driver-functions.md](../../software/kernel/driver-functions.md) and [opengl/opengl.md](../../software/opengl/opengl.md):

| Offset | Content as the kernel reads it | Reader |
|---|---|---|
| 128 | saved primitive word: type in bits 3:0 (0 to 10; 11 or more means none: the kernel's restart treats any type above 10 as 15, the type its own select words send, at `odsy_ctxsw.o` offset 0x4c98 of the 6.5.30m object), counts in bits 5:4 and 7:6, further fields 23:11 | `gf_OdsyPcxSwap`, `odsyRestartContext` |
| 132 | vertex descriptor word 0 for `odsyRestoreVB`; selectors for the attribute slots | `odsyRestartContext` |
| 140 + 8v | vertex descriptor for vertex v = 0 to 3 | `odsyRestoreVertex` |
| 172 | pixel count of an interrupted programmed-I/O transfer | `odsyRestoreGfe`, `odsyRestartContext` |
| 176, 180, 188 | the partial command words and their count ([partial-command-recovery.md](../../software/kernel/partial-command-recovery.md)) | `odsyRestartContext` |
| 184 | transfer-format word of an interrupted pixel transfer | `odsyRestoreGfe`, `odsyRestorePIOPixel` |
| 256 + 4v, 768 + 16v + 4j | position command word and operands of vertex v | `odsyRestoreVertex` |
| 272 to 544 in steps of 16 (not 464), operands 832 to 1920 | the seventeen attribute slots, four entries each | `odsyRestoreVB` |
| 576, 592, 608, 624 with payloads at 2048, 2112, 2176, 2240 | four saved packets, header with payload length in bits 13:10 | `odsyRestoreGfe` |
| 2300 | completion word, written by the board | save wait loops |
| 2304 on | glGet read-back table (register 0x4014 = 18 cache lines of 128 bytes) | libGLcore |

Bytes the kernel never reads (most of the 16 KB: for example 4 to 127 outside the partial words, 2304 to 16383 beyond the table's own size) are **unknown**: no shipped kernel depends on them, and only a record read back after a save would show what the board puts there. The register shadow the kernel replays is a separate structure (`H`, offset 176 of the context), written by the library, not by the board.

## What would settle the rest

- The board-side record layout and a never-used slot's contents: a record read back after a save with a known command stream, or the board's context-memory description. No document held here has either.
- Whether the select sequence alone is enough for a second context on a quiet board: IRIX relies on the library's own stream after it, so only a board run with that stream cut down would show what is inherited.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | The switch port and save-area registers (+0x118000, +0x4004, +0x400c): [the kernel's decision](#the-kernels-decision-in-gf_odsypcxswap); the rest of the map is [README.md](README.md#8-register-map) |
| reset values | [The save record](#the-save-record) as created; [what a never-used slot holds](#the-kernels-decision-in-gf_odsypcxswap) is unknown |
| bring-up sequence | [What the library sends for a fresh context](#what-the-library-sends-for-a-fresh-context-the-minimal-state-a-context-needs-in-practice) |
| interrupts | Not applicable: the switch completes through the word at +2300, which the kernel polls under a 1500-tick timeout |
| DMA and descriptor formats | The board writes the save record at the announced physical address: [the save record](#the-save-record) |
| byte order | As every FIFO and port store: [README.md](README.md#12-byte-order-of-64-bit-stores-to-the-fifo-ports) |
| error behaviour | A set teardown word ends the switch; a save that times out tears the board down ([partial-command-recovery.md](../../software/kernel/partial-command-recovery.md#teardown-and-kill-paths)) |
| timing and ordering | [The kernel's decision](#the-kernels-decision-in-gf_odsypcxswap): save, completion word, take the context off, announce the incoming record, select or replay |
| revision differences | IP30 and IP35 take the same branches; no board-revision test is in the replay-or-select decision |
| software expectations | [The kernel's decision](#the-kernels-decision-in-gf_odsypcxswap) and [the library's stream](#what-the-library-sends-for-a-fresh-context-the-minimal-state-a-context-needs-in-practice) |
| pixel formats and arithmetic | Not applicable: this path carries state words, not pixels |
| algorithms | The replay-or-select rule in [the kernel's decision](#the-kernels-decision-in-gf_odsypcxswap) |
| errata and driver workarounds | Not applicable: no workaround specific to a new context was found in `gf_OdsyPcxSwap` or `gf_OdsyCreateDDRN`; chip-wide ones are in [README.md](README.md#errata-and-driver-workarounds) |
| board wiring | Not applicable: nothing on this path leaves the chip's host interface |

Checklist: complete

## Cold read

Last read at ffccaa18c375 on 2026-12-28 (QEMU `sgi-origami` b9ee65669ee1, iris fork 2ae6ead2513c): 4 gaps fixed, 4 hardware-only, 4 model approximations listed below.

Hardware-only:

- What selecting a slot loads, and what a never-used slot holds.
- The board's own layout of the save record and the bytes no kernel reads.
- Reset values of the state a first draw does not send.
- What blocks 0x007, 0x04c and 0x250 to 0x257 do on the board.

Model approximations:

- One copy of register state and no per-slot state: the slot in the select operand is ignored, so a select-only switch-in inherits the previous context's state.
- The select sequence's `0x741` after `0x740` = 0x1ed is reported as unimplemented on every select-only switch-in.
- A save writes the model's own primitive and attribute words into the record; it never writes the partial-command words at 176 to 188.
- A switch with no save-area address programmed writes no completion word.
