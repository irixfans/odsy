<!-- generated from devices/board/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 5497967db5c742db2c249778fcd17f1426be4f9a5aed18c2f306b4d996a71e9f -->

# VPro (Odyssey) graphics board: widget identity, board

Offsets and word layouts for the VPro (Odyssey, BUZZ, V6, V8, V10, V12) board window: crossbar widget header, straps, SDRAM configuration, interrupts, flow control, FIFO ports and context save. Constants named BOARD_* are offsets from the start of the window unless the description says otherwise. How each is used is in [board-registers.md](board-registers.md); the checklist and cold read are on the [board page](README.md); the bits of the flags word (0x1014) and status word 0 (0x1064) are the FLAGS_ and STATUS0_ macros of the hand-written [BUZZ](../buzz/README.md) header. Most BUZZ internal registers are not listed because no shipped code names them.

Unit `board`, macro prefix `ODSY`.
Default source: odsy binary analysis of the shipped kernel board routines.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `FLOW_CONFIG` | 32 | established | odsy binary analysis of the shipped kernel board routines |
| `HOST_FLOW_MODE` | 32 | established | odsy binary analysis of the shipped kernel board routines |
| `INTR_CTL_HI` | 32 | inferred | odsy binary analysis of the shipped kernel board routines |
| `INTR_GROUP` | 16 | inferred | odsy binary analysis of the shipped kernel board routines |
| `INTR_VECTOR` | 32 | established | odsy binary analysis of the shipped kernel board routines |
| `MASTER_ID` | 32 | established | odsy binary analysis of the shipped kernel board routines |
| `SDRAM_CFG` | 32 | inferred | odsy binary analysis of the shipped kernel board routines |
| `STATS_CTL` | 32 | established | odsy binary analysis of the shipped kernel board routines |
| `STRAP` | 32 | inferred | odsy binary analysis of the shipped kernel board routines |
| `WIDGET_CONTROL` | 32 | established | odsy binary analysis of the shipped kernel board routines |
| `WIDGET_ID` | 32 | inferred | odsy binary analysis of the shipped kernel board routines |

### Word `FLOW_CONFIG`

Flow-control configuration (0x1074), stored by the kernel and never read back. Field names are those of the IRIX standalone diagnostic library; what the board does with them is not shown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24:23 | `mode` | established |  | odsy binary analysis of the shipped kernel board routines | 0 disabled, 1 Octane host chip, 2 and 3 other host modes |
| 21 | `display_enable` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 20:17 | `dest_id` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 16:12 | `credit_tnum` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 11 | `bypass` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 10 | `coherent` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 9:0 | `timeout` | established |  | odsy binary analysis of the shipped kernel board routines | ticks; IRIX writes 200 |

### Word `HOST_FLOW_MODE`

Not a board register: the flow-control mode register of the Octane host chip (HEART), at HOST_FLOW_MODE_OFFSET from the HEART base. Bit 8 + n enables processor n, and the two-bit field at 10 + 2n holds n.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:12 | `owner_cpu1` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 11:10 | `owner_cpu0` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 9 | `attach_cpu1` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 8 | `attach_cpu0` | established |  | odsy binary analysis of the shipped kernel board routines |  |

### Word `INTR_CTL_HI`

Interrupt control, high word (0x1044), as the kernel's interrupt set-up stores it. Bits 28:19 are an INTR_GROUP; which of bits 18:16 belongs to which routed source is inferred, not shown by any shipped store.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `bit29` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 28:19 | `group` | inferred |  | odsy binary analysis of the shipped kernel board routines |  |
| 18:16 | `enables` | inferred |  | odsy binary analysis of the shipped kernel board routines |  |
| 15:0 | `addr_hi` | established |  | odsy binary analysis of the shipped kernel board routines |  |

### Word `INTR_GROUP`

One interrupt header group (ten bits, held in a 16-bit view), as the kernel builds it for each routed source: the same ten bits sit in three places in the shipped stores (bits 9:0, 19:10 and 29:20 of 0x105c, and bits 28:19 of 0x1044). Layout: odsy binary analysis of the kernel's interrupt set-up; roles as target, transaction number and barrier: inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:6 | `target` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 5:1 | `txn` | inferred |  | odsy binary analysis of the shipped kernel board routines |  |
| 0 | `barrier` | inferred |  | odsy binary analysis of the shipped kernel board routines |  |

### Word `INTR_VECTOR`

The four interrupt vectors the kernel stores at BOARD_INTR_VECTOR (0x1054).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `sync` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 23:16 | `retrace` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 15:8 | `dma` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 7:0 | `flag` | established |  | odsy binary analysis of the shipped kernel board routines |  |

### Word `MASTER_ID`

The word board reset stores at BOARD_MASTER_ID_A (0x4014). BOARD_MASTER_ID_B (0x4044) has another layout, with the id in bits 7:4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `bit24` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 23:20 | `master` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 18 | `bit18` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 15:0 | `code` | established |  | odsy binary analysis of the shipped kernel board routines |  |

### Word `SDRAM_CFG`

SDRAM configuration (0x1004). Reset stores the host widget id and the strap's size, bank and latency codes, pulses the reset bit and sets the enable bit last.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:19 | `host_id` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 8 | `enable` | inferred |  | odsy binary analysis of the shipped kernel board routines |  |
| 5 | `reset` | inferred |  | odsy binary analysis of the shipped kernel board routines |  |
| 4:3 | `size` | established | mb32=0, mb64=1, mb128=2 | odsy binary analysis of the shipped kernel board routines |  |
| 2 | `banks` | established | two=0, four=1 | odsy binary analysis of the shipped kernel board routines |  |
| 1 | `cas` | established | cas3=0, cas2=1 | odsy binary analysis of the shipped kernel board routines |  |

### Word `STATS_CTL`

Statistics control (0x402c), built from a user argument by the performance-statistics ioctl. Reset stores 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `fixed_top` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 27 | `fixed_mid` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 10:8 | `select` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 6 | `flag_c` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 5 | `flag_b` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 4 | `flag_a` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 3:0 | `size_exp` | established |  | odsy binary analysis of the shipped kernel board routines |  |

### Word `STRAP`

The levels and straps word read at BOARD_LEVELS_STRAPS (0x106c). The two level fields count doublewords waiting in the display FIFO and in the front end's input FIFO.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:30 | `sdram_size` | established | mb32=0, mb64=1, mb128=2, mb32_alt=3 | odsy binary analysis of the shipped kernel board routines |  |
| 29 | `banks` | established | two=0, four=1 | odsy binary analysis of the shipped kernel board routines |  |
| 28 | `cas` | established | cas3=0, cas2=1 | odsy binary analysis of the shipped kernel board routines |  |
| 27:24 | `board_rev` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 15:7 | `command_level` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 6:0 | `display_level` | established |  | odsy binary analysis of the shipped kernel board routines |  |

### Word `WIDGET_CONTROL`

Widget control (0x24). The link reset clears it, so the driver restores it with the widget number in bits 3:0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:12 | `credit` | established |  | odsy binary analysis of the shipped kernel board routines |  |
| 9 | `big_endian` | established |  | odsy binary analysis of the shipped kernel board routines |  |

### Word `WIDGET_ID`

Widget identification (0x4). Bits 31:28 are the revision type; part 0xc013 and manufacturer 0x23 follow the crossbar layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `variant` | inferred |  | odsy binary analysis of the shipped kernel board routines |  |
| 30:28 | `revision` | inferred |  | odsy binary analysis of the shipped kernel board routines |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BOARD_ABORT` | 0x100c | inferred | odsy binary analysis of the shipped kernel board routines | Abort and reset, write only. IRIX writes 0x200 on newer Crossbow revisions, else 0x16d followed by 0 |
| `BOARD_BUFFER_B_CLEAR` | 0x10cc | established | odsy binary analysis of the shipped kernel board routines | Write: one bit per window id, show buffer A |
| `BOARD_BUFFER_B_SET` | 0x10c4 | inferred | odsy binary analysis of the shipped kernel board routines | Write: one bit per window id, show buffer B |
| `BOARD_BUFFER_B_STATE` | 0x10d4 | inferred | odsy binary analysis of the shipped kernel board routines | Read once per retrace: the buffer each window id shows |
| `BOARD_CMD_FIFO_PORT` | 0x110000 | established | odsy binary analysis of the shipped kernel board routines | Command FIFO, 32 or 64-bit stores at this one address |
| `BOARD_CMD_WINDOW_2` | 0x120000 | inferred | odsy binary analysis of the shipped kernel board routines | Second command-word window, used by the OpenGL library only |
| `BOARD_CTX_SAVE_ADDR_HI` | 0x4004 | established | odsy binary analysis of the shipped kernel board routines | Context-save buffer physical address, bits 47:32 |
| `BOARD_CTX_SAVE_ADDR_LO` | 0x400c | established | odsy binary analysis of the shipped kernel board routines | Context-save buffer physical address, bits 31:0 |
| `BOARD_CTX_SAVE_PORT` | 0x118000 | established | odsy binary analysis of the shipped kernel board routines | Context-save request, one 64-bit store: (7 << 40) \| (slot << 16) \| 1 |
| `BOARD_DIAG_ADDR_HI` | 0x404c | inferred | odsy binary analysis of the shipped kernel board routines | Only ever stored 0 at reset; diagnostic-region role is a reading from position |
| `BOARD_DIAG_ADDR_LO` | 0x4054 | inferred | odsy binary analysis of the shipped kernel board routines | Only ever stored 0 at reset; low half of BOARD_DIAG_ADDR_HI by position |
| `BOARD_DIAG_MODE` | 0x405c | inferred | odsy binary analysis of the shipped kernel board routines | Only ever stored 0 at reset; role unknown |
| `BOARD_DISPLAY_FIFO_PORT` | 0x400000 | established | odsy binary analysis of the shipped kernel board routines | Display back-end FIFO, 64-bit stores of header and data |
| `BOARD_DISPLAY_ID_POS` | 0x23380c | established | odsy binary analysis of the shipped kernel board routines | Read at init; bits 2:0 are the PB&J version |
| `BOARD_DISPLAY_ID_VERSION_MASK` | 0x7 | established | odsy binary analysis of the shipped kernel board routines | Mask for the version at BOARD_DISPLAY_ID_POS, not an offset |
| `BOARD_ERR_ADDR_HI` | 0x14 | established | odsy binary analysis of the shipped kernel board routines | Crossbar error address, upper word, read |
| `BOARD_ERR_ADDR_LO` | 0x1c | established | odsy binary analysis of the shipped kernel board routines | Crossbar error address, lower word, read |
| `BOARD_ERR_COMMAND` | 0x44 | established | odsy binary analysis of the shipped kernel board routines | Crossbar error command; the error handler reads it, then stores 0 |
| `BOARD_FLAGS` | 0x1014 | established | odsy binary analysis of the shipped kernel board routines | Interrupt flags, read and write; IRIX writes it only to set flag 9 and to clear flag 11 by read-modify-write |
| `BOARD_FLAG_CLEAR` | 0x101c | inferred | odsy binary analysis of the shipped kernel board routines | Write one to clear flags |
| `BOARD_FLAG_INTR_DISABLE` | 0x103c | established | odsy binary analysis of the shipped kernel board routines | Write: clear flag interrupt enables |
| `BOARD_FLAG_INTR_ENABLE` | 0x1034 | established | odsy binary analysis of the shipped kernel board routines | Flag interrupt enable mask, read; writes set bits (that they only set is inferred) |
| `BOARD_FLOW_CLEAR` | 0x1084 | established | odsy binary analysis of the shipped kernel board routines | Flow-control clear, pulsed 0, 1, 0 |
| `BOARD_FLOW_CONFIG` | 0x1074 | established | odsy binary analysis of the shipped kernel board routines | Flow-control configuration, write; layout FLOW_CONFIG |
| `BOARD_FLOW_OFF` | 0x107c | inferred | odsy binary analysis of the shipped kernel board routines | Flow control off: 1 at detach, 0 at attach |
| `BOARD_INTR_CTL_HI` | 0x1044 | established | odsy binary analysis of the shipped kernel board routines | Destination upper word for flag, DMA, retrace and sync interrupts; layout INTR_CTL_HI |
| `BOARD_INTR_CTL_LO` | 0x104c | established | odsy binary analysis of the shipped kernel board routines | Lower 32 address bits of that destination |
| `BOARD_INTR_DEST_HI` | 0x34 | established | odsy binary analysis of the shipped kernel board routines | Destination of the crossbar error interrupt, upper word: vector, target, address 47:32 |
| `BOARD_INTR_DEST_LO` | 0x3c | established | odsy binary analysis of the shipped kernel board routines | Destination of the crossbar error interrupt, address 31:0 |
| `BOARD_INTR_HEADER` | 0x105c | inferred | odsy binary analysis of the shipped kernel board routines | Three INTR_GROUP copies at bits 9:0, 19:10 and 29:20 |
| `BOARD_INTR_VECTOR` | 0x1054 | established | odsy binary analysis of the shipped kernel board routines | Four vectors; layout INTR_VECTOR |
| `BOARD_LEVELS_STRAPS` | 0x106c | established | odsy binary analysis of the shipped kernel board routines | Read only: straps in bits 31:24, FIFO levels in bits 15:0 (layout STRAP); the hardware name is unknown |
| `BOARD_MASTER_ID_A` | 0x4014 | established | odsy binary analysis of the shipped kernel board routines | Write once at reset; layout MASTER_ID |
| `BOARD_MASTER_ID_B` | 0x4044 | established | odsy binary analysis of the shipped kernel board routines | Write once at reset: id in bits 7:4, bits 16, 15:14 and 3:2 set |
| `BOARD_NIC_CONTROL` | 0x10dc | established | odsy binary analysis of the shipped kernel board routines | One-wire control of the board identity part, read and write on Octane hosts: pulse width in bits 19:10, sample offset 9:2, done 1, level 0 (the two field positions are inferred). |
| `BOARD_REQ_TIMEOUT` | 0x2c | established | odsy binary analysis of the shipped kernel board routines | Crossbar request timeout; only the Fuel and Tezro PROM diagnostic touches it |
| `BOARD_REQ_TIMEOUT_BITS` | 0x14 | established | odsy binary analysis of the shipped kernel board routines | Width of BOARD_REQ_TIMEOUT in bits, not an offset |
| `BOARD_REQ_TIMEOUT_MASK` | 0xfffff | established | odsy binary analysis of the shipped kernel board routines | Implemented bits of BOARD_REQ_TIMEOUT, not an offset |
| `BOARD_SCAN_ADDR_HI` | 0x109c | established | odsy binary analysis of the shipped kernel board routines | PROM label only (SCAN_ADDR_HI); stored 0 at reset |
| `BOARD_SCAN_ADDR_LO` | 0x10a4 | established | odsy binary analysis of the shipped kernel board routines | PROM label only (SCAN_ADDR_LO); stored 0 at reset |
| `BOARD_SCAN_CONFIG` | 0x108c | established | odsy binary analysis of the shipped kernel board routines | PROM label only (SCAN_CONFIG); stored 0 at reset |
| `BOARD_SCAN_GO` | 0x10ac | established | odsy binary analysis of the shipped kernel board routines | PROM label only (SCAN_GO); stored 0 at reset |
| `BOARD_SDRAM_CONFIG` | 0x1004 | established | odsy binary analysis of the shipped kernel board routines | SDRAM configuration, write; layout SDRAM_CFG. The SDRAM-controller role is inferred |
| `BOARD_SHADOW_ADDR_HI` | 0x4034 | established | odsy binary analysis of the shipped kernel board routines | Host region the board is thought to write (software sync), address bits 47:32 |
| `BOARD_SHADOW_ADDR_LO` | 0x403c | established | odsy binary analysis of the shipped kernel board routines | The same region, address bits 31:0 |
| `BOARD_STARTUP_PROBE_POS` | 0x201594 | established | odsy binary analysis of the shipped kernel board routines | Read by IRIX before the microcode load |
| `BOARD_STARTUP_PROBE_VALUE` | 0x3d0046 | established | odsy binary analysis of the shipped kernel board routines | Value IRIX requires there after sending command word 0x00010046, else it skips the load |
| `BOARD_STATS_ADDR_HI` | 0x401c | established | odsy binary analysis of the shipped kernel board routines | Statistics region address, bits 47:32 |
| `BOARD_STATS_ADDR_LO` | 0x4024 | established | odsy binary analysis of the shipped kernel board routines | Statistics region address, bits 31:0 |
| `BOARD_STATS_CONTROL` | 0x402c | established | odsy binary analysis of the shipped kernel board routines | Statistics control, write; layout STATS_CTL |
| `BOARD_STATUS0` | 0x1064 | established | odsy binary analysis of the shipped kernel board routines | Status word 0, read only |
| `BOARD_SWAP_TIMING` | 0x10bc | inferred | odsy binary analysis of the shipped kernel board routines | Write: one bit per window id, swap-timing select |
| `BOARD_SWAP_TRIGGER` | 0x10b4 | inferred | odsy binary analysis of the shipped kernel board routines | Write: one bit per window id, request a buffer swap |
| `BOARD_WIDGET_CONTROL` | 0x24 | established | odsy binary analysis of the shipped kernel board routines | Widget control; layout WIDGET_CONTROL |
| `BOARD_WIDGET_ID` | 0x4 | established | odsy binary analysis of the shipped kernel board routines | Widget identification, read; layout WIDGET_ID |
| `BOARD_WIDGET_STATUS` | 0xc | established | odsy binary analysis of the shipped kernel board routines | Crossbar widget status: bit 8 response time-out, 7 address error, 6 packet format error |
| `BOARD_XBAR_INTR_CONFIG` | 0x5c | inferred | odsy binary analysis of the shipped kernel board routines | Crossbar interrupt configuration, write |
| `HOST_FLOW_MODE_OFFSET` | 0x40 | established | odsy binary analysis of the shipped kernel board routines | Offset in the HEART register block, not in the board window |
| `MASTER_ID_CODE_VALUE` | 0x12 | established | odsy binary analysis of the shipped kernel board routines | Value of the code field of MASTER_ID |
| `PIO_WINDOW_BYTES` | 0x401000 | established | odsy binary analysis of the shipped kernel board routines | Bytes of the window the IRIX kernel maps; OpenBSD maps 0x410000 |
| `REV_TYPE_B_BIAS` | 0x8 | established | odsy binary analysis of the shipped kernel board routines | Subtracted from a type B revision nibble |
| `RGBA12_MIN_MEMORY_MB` | 0x80 | established | odsy binary analysis of the shipped kernel board routines | Board memory, in MB, from which the driver offers 12-bit RGBA |
| `STATS_CTL_FIXED_BITS` | 0x88000000 | established | odsy binary analysis of the shipped kernel board routines | Bits the driver always sets in STATS_CTL |
| `WIDGET_ID_TYPE_A_FIRST` | 0x1 | established | odsy binary analysis of the shipped kernel board routines | First revision nibble of type A |
| `WIDGET_ID_TYPE_A_LAST` | 0x3 | established | odsy binary analysis of the shipped kernel board routines | Last revision nibble of type A |
| `WIDGET_ID_TYPE_B_FIRST` | 0x9 | established | odsy binary analysis of the shipped kernel board routines | First revision nibble of type B |
| `WIDGET_ID_TYPE_B_LAST` | 0xf | established | odsy binary analysis of the shipped kernel board routines | Last revision nibble of type B |
| `WIDGET_ID_TYPE_MASK` | 0xf | established | odsy binary analysis of the shipped kernel board routines | Mask of the revision nibble after shifting |
| `WIDGET_ID_TYPE_SHIFT` | 0x1c | established | odsy binary analysis of the shipped kernel board routines | Shift of the revision nibble in the word at BOARD_WIDGET_ID |
| `WIDGET_MFR` | 0x23 | established | odsy binary analysis of the shipped kernel board routines | Crossbar manufacturer number |
| `WIDGET_PART` | 0xc013 | established | odsy binary analysis of the shipped kernel board routines | Crossbar part number |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `FLOW_CONFIG` | 0x9180c8 | example | mode=1, dest_id=8, credit_tnum=24, timeout=200 |
| `HOST_FLOW_MODE` | 0x1200 | example | attach_cpu0=0, attach_cpu1=1, owner_cpu0=0, owner_cpu1=1 |
| `INTR_CTL_HI` | 0x2bcf0123 | example | bit29=1, group=377, enables=7, addr_hi=291 |
| `INTR_GROUP` | 0x179 | example | barrier=1, txn=28, target=5 |
| `INTR_VECTOR` | 0x4030201 | example | flag=1, dma=2, retrace=3, sync=4 |
| `MASTER_ID` | 0x1340012 | example | code=18, bit18=1, master=3, bit24=1 |
| `STATS_CTL` | 0x88000000 | vector | fixed_mid=1, fixed_top=1 |
| `STRAP` | 0xa1000000 | example | sdram_size=2, banks=1, cas=0, board_rev=1 |
| `WIDGET_CONTROL` | 0x4200 | vector | big_endian=1, credit=4 |
| `WIDGET_ID` | 0xa0000000 | example | variant=1, revision=2 |
