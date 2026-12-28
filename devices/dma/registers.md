<!-- generated from devices/dma/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 a4fd7db7f7982dd5eabe0957fe602a622267cf962f07227bade395084a8f3243 -->

# VPro (Odyssey) "Buzz" graphics ASIC: host DMA engine

DMA-engine descriptor words of the Odyssey board: the kick words, the transfer entry and its tag.

Also searched as: VPro DMA kick, DMA descriptor, page list, translation table, command 0xe01 and 0xe03, DMA tag word 0x00010a5a, DMA_DONE flag.

The kick names a 128-byte entry in host memory: a 32-byte image header (eight big-endian words, laid out as in [pixel paths](../buzz/pixel-paths.md#the-header)) followed at byte 32 by the page list. How the kernel builds, sends and retires entries, and what the board must do in return, are on the [dma page](README.md), which also holds the [behaviour checklist](README.md#behaviour-checklist) for the engine.

Cold read: last read at 55fd6a1b on 2026-12-28 against QEMU `sgi-origami` b9ee65669ee1 and its engine at iris fork 2ae6ead2513c: 5 gaps fixed, 6 hardware-only, 5 model approximations. Hardware-only, because no shipped software or published source shows the board's side: what kick id 0xe03 does; what word 7 bits 29, 28 and 25 mean; how the board walks the entry and page list, including a list with no end inside 12 pairs; when the tag and flag bit 11 are written relative to the data, and whether the tag store is atomic; what the board does with an entry it cannot fetch; and the engine's state after reset. Model approximations: it never sets flag bit 11, so the field diagnostic's poll would time out; it takes the kicked and page-list addresses unchanged as guest physical addresses; it writes the tag outside its XIO DMA path; it logs 0xe03 and moves no data; and it stops after 12 page pairs without reporting a missing end.

Unit `dma`, macro prefix `DMA`.
Default source: odsy binary analysis of the shipped kernel DMA routines.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `ENTRY_W7` | 32 | inferred | odsy binary analysis of the shipped kernel DMA routines |
| `KICK_A_HI` | 32 | established | odsy binary analysis of the shipped kernel DMA routines |
| `KICK_A_LO` | 32 | established | odsy binary analysis of the shipped kernel DMA routines |
| `KICK_B_HI` | 32 | established | odsy binary analysis of the shipped kernel DMA routines |
| `KICK_B_LO` | 32 | established | odsy binary analysis of the shipped kernel DMA routines |
| `PAGE_W0` | 32 | established | odsy binary analysis of the shipped kernel DMA routines |
| `PAGE_W1` | 32 | established | odsy binary analysis of the shipped kernel DMA routines |
| `TAG_W0` | 32 | inferred | odsy binary analysis of the shipped kernel DMA routines |
| `TAG_W1` | 32 | established | odsy binary analysis of the shipped kernel DMA routines |

### Word `ENTRY_W7`

Header word 7 as the descriptor builder leaves it. The kernel forces the
top byte before it builds descriptors: bits 29, 28 and 25 always set (meaning unknown),
bit 24 set for a board-to-host transfer, bits 27 and 30 kept from the
caller. Bits 24, 27 and 30 are the same bits as WRITE_HEADER.read_dir,
WRITE_HEADER.transform and WRITE_HEADER.differs in generated/c/buzz.h. Bit 31 is added
by the builder to the last descriptor of a board-to-host request.

The word is at byte 28 of the entry. Its bits 18:16 give host bytes a
pixel through the driver's table 2, 4, 8, 16, 12, 1, 6, 3 (codes 0 to 7).
For each entry the builder also rewrites header word 1 (x in the low half,
y in the high half), word 3 (width low, height high) and word 6 bits 19:0
(row length in bytes); word 5 is the gap in host memory after each row.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `irq_after` | inferred |  | odsy binary analysis of the shipped kernel DMA routines | set on the last entry of a board-to-host request; asks for the DMA-done interrupt |
| 30 | `differs` | established |  | odsy binary analysis of the shipped kernel DMA routines | kept from the caller |
| 29 | `fixed29` | established |  | odsy binary analysis of the shipped kernel DMA routines |  |
| 28 | `fixed28` | established |  | odsy binary analysis of the shipped kernel DMA routines |  |
| 27 | `transform` | established | plain=0, transform=1 | odsy binary analysis of the shipped kernel DMA routines | kept from the caller; when set the driver wraps the data in a primitive |
| 25 | `fixed25` | established |  | odsy binary analysis of the shipped kernel DMA routines |  |
| 24 | `read_dir` | established | write=0, read=1 | odsy binary analysis of the shipped kernel DMA routines | direction |

### Word `KICK_A_HI`

First of the four kick words and a command word: bits 13:10 read as 3,
the count of words that follow (KICK_A_LO, KICK_B_HI, KICK_B_LO). The
driver sends the four as two 64-bit stores to the start of the command
FIFO port's window, KICK_A_HI:KICK_A_LO then KICK_B_HI:KICK_B_LO, each
followed by `sync`. The address they carry is the entry's physical
address, bits 47:0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `id` | established | plain=3585, variant=3587 | odsy binary analysis of the shipped kernel DMA routines |  |

### Word `KICK_A_LO`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:23 | `addr_hi` | established |  | odsy binary analysis of the shipped kernel DMA routines | entry address bits 47:41 |
| 16:0 | `addr_lo` | established |  | odsy binary analysis of the shipped kernel DMA routines | entry address bits 40:24 |

### Word `KICK_B_HI`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:23 | `addr_hi` | established |  | odsy binary analysis of the shipped kernel DMA routines | entry address bits 23:17 |
| 16:0 | `addr_lo` | established |  | odsy binary analysis of the shipped kernel DMA routines | entry address bits 16:0 |

### Word `KICK_B_LO`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `zero` | established |  | odsy binary analysis of the shipped kernel DMA routines |  |

### Word `PAGE_W0`

Page entry: 8 bytes, two words, one per run of host memory in order,
the first at byte 32 of the 128-byte entry. Read as one big-endian
doubleword, bits 63:16 are the run's host physical address and bits 15:0
the count, at most 16384. established as the arithmetic the page-list
builder performs. The count is bytes of row data only: the builder drops
the header's gap after each row without counting it, so a run's address
span is longer than its count when the gap is nonzero, and a gap that
runs past the end of a run moves the next entry's address on. The list
ends with an entry whose word 0 and count are zero.
  word 0  the physical address bits 47:16
  word 1  the physical address bits 15:0 in 31:16, the count in 15:0

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `addr` | established |  | odsy binary analysis of the shipped kernel DMA routines |  |

### Word `PAGE_W1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `addr_lo` | established |  | odsy binary analysis of the shipped kernel DMA routines | odsy binary analysis: generatePageTable, store at 0x6d8 |
| 15:0 | `count` | established |  | odsy binary analysis of the shipped kernel DMA routines | odsy binary analysis: generatePageTable, store at 0x6d8 |

### Word `TAG_W0`

Operand 0 of the tag word (block 0x25a), sent after the last kick of a
request. slot indexes 16-bit words in the software-sync buffer, whose
physical address the kernel stores to board 0x4034 (bits 47:32) and
0x403c (bits 31:0). The board is inferred to store TAG_W1's low 16 bits,
big-endian, at that address plus twice the slot. flag set is inferred to
ask for a sync-source interrupt after the store.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `flag` | established | set=1 | odsy binary analysis of the shipped kernel DMA routines |  |
| 14:0 | `slot` | inferred |  | odsy binary analysis of the shipped kernel DMA routines |  |

### Word `TAG_W1`

Operand 1 of the tag word. The tag counts requests modulo 128. The kernel
initialises the halfword in memory to 0xffff and takes a high byte of
0x5a as a tag the board wrote.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `marker` | established | tag=90 | odsy binary analysis of the shipped kernel DMA routines |  |
| 7:0 | `tag` | established |  | odsy binary analysis of the shipped kernel DMA routines |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `DONE_FLAG_BIT` | 0xb | established | odsy binary analysis of the shipped kernel DMA routines | bit of the flags word (0x1014). The kernel clears it before each kick (0x800 to 0x101c; the diagnostic path rewrites 0x1014) and only the diagnostic polls it. That the board sets it on completion is inferred |
| `ENTRY_BYTES` | 0x80 | established | odsy binary analysis of the shipped kernel DMA routines |  |
| `ENTRY_HDR_BYTES` | 0x20 | established | odsy binary analysis of the shipped kernel DMA routines |  |
| `ENTRY_MAX_BYTES` | 0x24000 | established | odsy binary analysis of the shipped kernel DMA routines | 147456. The driver splits a request at this size (established); that it is what 12 page pairs cover is inferred |
| `ENTRY_PAGES_MAX` | 0xc | established | odsy binary analysis of the shipped kernel DMA routines | page entries that fit in bytes 32 to 127, the zero entry included |
| `KICK_ADDR_BITS` | 0x30 | established | odsy binary analysis of the shipped kernel DMA routines |  |
| `PAGE_CHUNK_BYTES` | 0x4000 | established | odsy binary analysis of the shipped kernel DMA routines | the largest chunk a page entry is built from; whether it is a page size or only a software chunk size: inferred |
| `PAGE_ENTRY_BYTES` | 0x8 | established | odsy binary analysis of the shipped kernel DMA routines |  |
| `TAG_CMD_COUNT` | 0x2 | established | odsy binary analysis of the shipped kernel DMA routines |  |
| `TAG_CMD_ID` | 0x25a | established | odsy binary analysis of the shipped kernel DMA routines | block id of the class-1 tag word 0x00010a5a (two operands). Bit 15 is set in operand 0, not in this word; what it selects is inferred in README.md |
| `TAG_CMD_LOW16` | 0xa5a | established | odsy binary analysis of the shipped kernel DMA routines |  |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `ENTRY_W7` | 0x32000000 | example | read_dir=0, fixed25=1, transform=0, fixed28=1, fixed29=1, differs=0, irq_after=0 |
| `ENTRY_W7` | 0x33000000 | example | read_dir=1, fixed25=1, transform=0, fixed28=1, fixed29=1, differs=0, irq_after=0 |
| `ENTRY_W7` | 0xb3000000 | example | read_dir=1, fixed25=1, transform=0, fixed28=1, fixed29=1, differs=0, irq_after=1 |
| `KICK_A_HI` | 0xe01 | vector | id=3585 |
| `KICK_A_HI` | 0xe03 | vector | id=3587 |
| `PAGE_W1` | 0x200 | example | count=512 |
| `TAG_W0` | 0x8000 | example | slot=0, flag=1 |
| `TAG_W1` | 0x5a00 | vector | marker=90, tag=0 |
