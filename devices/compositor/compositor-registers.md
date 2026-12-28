# Register tables of the compositor test program

The compositor diagnostic `usr/diags/compositor/bin/sting` carries one table per compositor chip, giving each register's name, a permission code, a default value and a shadow value (`userland/vpro-tool-functions.md`, "register tables and typed register access"). The registers are reached by number through a chip address byte (the read byte is the write byte plus 1) over the two-wire bus or the driver's compositor request. Release IRIX 6.5.30m; every row is read from the file's `CCX_regs`, `CTX_regs` and `CHIC_regs` objects by a script that walks the 16-byte records (name pointer at +0, permission byte at +4, default at +8, shadow at +0xc) and skips records named `void`. The permission codes 1 and 5 are **established** by `TEST_CHIC`, `TEST_CCXregs` and `TEST_CTXregs`: a register with code 5 is written with random data and read back and compared with the shadow, one with code 1 is read and compared with its default, and the tests touch no other code. What codes 0, 2, 3 and 4 mean is **inferred** from the register names, as the column says; code 0 ("not implemented") is the weakest reading, because the X module writes six of the seven code-0 registers (0x40 to 0x44 and 0x50, its genlock set-up, [compositor-behaviour.md](compositor-behaviour.md#how-the-x-module-drives-it)), so code 0 means only that the test program has no test for the register. Only the CCX table is in [registers.toml](registers.toml); the CTX and CHIC numbers are in the tables below alone. Names, numbers, codes and defaults are copied from the tables; what a register does is not in the file. In the tables below and in `registers.toml`, **established** grades the name, number and default (read from the file), while the direction of each register is a reading of the code and carries its own rating in the row: for registers `CCX_NIC_0` and `CCX_NIC_1` and for `CHIC_MASTER_RESET` and `CHIC_CCX_RESET` the direction is inferred.

Also searched as: compositor register map, `sting` register tables, `CCX_regs`, `CTX_regs`, `CHIC_regs`, tile registers, compositor gamma LUT, genlock PFD registers, `CHIC_STATUS`, `CCX_DONE`, compositor CRC, ATPG, register 0x57, register 0x5a.

## How a register is accessed

The two-wire sequence, the data widths (32 bits for `CCX` and `CHIC`, 16 for `CTX`) and the byte order, least significant byte first, are in [register access on the wire](compositor-behaviour.md#where-it-sits-and-how-it-is-reached). Beyond that:

- The register number is one byte, and software sends it again for every register. Whether the chips advance it during a longer transfer is **unknown**: no shipped software depends on it.
- A refused acknowledge ends the transfer. The kernel returns -14 and, for a read, stores 0, except for the data phase of a read ([probe and bring-up](compositor-behaviour.md#probe-and-bring-up)). What the chips return for a number missing from the tables is **unknown**; no shipped software reads one. The test of `CHIC` reads number 0xff expecting its software copy, 0 (`TEST_CHIC`, 0x10008434).
- The kernel reaches `CCX` and `CHIC` itself. `sting` reaches `CTX` (and the clock chips) through the two-wire master inside `CCX`, registers 0x55 and 0x58 below (`writeReg`, 0x1002b86c), so `CTX` sits on that bus (**inferred** from the route).
- Decoding the shipped logic images (`ccx.mcs`, `ctx1.mcs`, [compositor install files](../../software/firmware/compositor-files.md)) would settle what the software cannot show here and in the unknowns below.

## Register fields

Bit layouts are **established** as what the named software writes or tests; names of what a bit does are **inferred** from the program's strings and file symbols unless marked otherwise. The `sting` routines named here are read out in [vpro-tool-functions.md](../../software/userland/vpro-tool-functions.md), the X module's in [odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md).

### `CCX` register 0: video control

The word the X module builds from a combination file, the stop value 1 and the start value 0x4020 are in [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it). `sting` adds two fields:

- Bits 2:1 select the background port, 0 to 3, shown where no tile lies (`hw_tile_set`, 0x100359d8).
- For the pattern generator it sets bits 5:3, so 4:3 are both 1 (`hw_switch_to_atpg_mode`, 0x10022a68).

The shipped combination files hold `TilingMode` 0 (one pipe), 1 (four tiles) or 5 (the 96 Hz files, two pipes) with `SyncComponent` 0, 1, 0 and the other sync words 1, so the X module's word is 0x1e4020 for the first two and 0x3e4020 for stereo (**inferred**, computed from the files and `odsyLdCombination` at 0x16abdf0).

### `CCX` registers 1 to 0x22: video timing

- Register 1: 0x1c31 for a pixel clock from 100 up to 210 MHz; `sting` writes 0x31 below 100 MHz (`load_clock_settings`, 0x1002e018). The meaning of the two values is **unknown**: no shipped software depends on more.
- Registers 2 and 3: line table. Bits 20:16 are the entry, 0 to 31; register 2 takes a line count in bits 7:0, register 3 a line type in bits 3:0. Register 4 is the line length (`write_line_luts`, 0x1002e754).
- Registers 5 to 0x22: edges, one register per signal edge. Each write is `memory << 26 | (position & 0x3ff) << 16 | 0xf`, repeated for every memory, 0 to 15, set in the format's mask (`write_edge_memories`, 0x1002e888). That routine's loop runs on to 0x28, over the tile registers, and writes a number only when the format file enables it. The low 0xf is **inferred** to be a write strobe.
- Register 0x1f also clears the edge memories: 16 writes of `n << 26 | ((n | n << 4 | n << 8) & 0x3ff) << 16` (`clear_edge_memories`, 0x1002e684).

The order of these writes in a format load is in [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it).

### `CCX` registers 0x23 to 0x2c: tiles

The layout of registers 0x23 to 0x2a is in [tile windows](compositor-behaviour.md#how-the-x-module-drives-it). `sting` further requires x values that are multiples of 4, a first column of 0 or at least 12, and an end column of at least 12; an unused tile is all zero. It clears bit 5 of register 0, writes the eight registers and sets the bit again (`hw_tile_set`, 0x100359d8). Where tiles overlap, the lower number wins (**inferred**, from the software model `which_tile`). No shipped software writes `CCX_TILE_TILE_SPARE0` or `1`.

### `CCX` registers 0x2d to 0x3e: gamma table

Three colours of 1024 entries of 10 bits, each colour with four read-back memories.

- Register 0x2d takes control values. `hw_lut_autoconfig` writes 2, 1, 2, 4, after which every entry reads back its own index (`TEST_LUT`), so the sequence loads a straight ramp (**inferred**); a format load writes 2 then 1 only. A host access is bracketed: 2, the accesses, then 4 (and for writes 2 before 4). What bits 0, 1 and 2 each do is **unknown**: no shipped software depends on more than these sequences.
- To write, put the first entry number in register 0x32, then write one word per three entries (bits 9:0, 19:10, 29:20), the entry advancing by itself (**inferred**: the number is written once per run), to register 0x2e (all colours), 0x2f (red), 0x30 (green) or 0x31 (blue) (`hw_lut_write`, 0x10034098).
- To read, write the entry number to register 0x32 and read the low 10 bits of one of registers 0x33 to 0x36 (red), 0x37 to 0x3a (green) or 0x3b to 0x3e (blue) (`hw_lut_read`, 0x10033cb4).

### `CCX` registers 0x40 to 0x53: genlock and output gain

Registers 0x41 to 0x44 take four pattern words from a sync format (high pattern low and high halves, then low pattern). Register 0x40 is 0x02800000, ORed with an 18-bit value from the format and with 0x80000 or 0x300000 by a format flag. Register 0x50 is a 13-bit vertical reset delay ORed with 0x4000. These are `odsyCompositorConfigurePLL` (0x1655f40) and `sting`'s `program_pfd` and `program_vert_reset`; what the patterns match is **unknown**: no shipped software depends on it. Nothing writes register 0x51. Register 0x53 is the output converter gain, written 0x4c4c4c (`set_dac_gain`, 0x1002ed34).

### `CCX` registers 0x55 to 0x59: two-wire master and port identity

Registers 0x55 and 0x56 are the control words of two buses, 0x58 and 0x59 their status. Bus 0 (0x55, 0x58) carries the clock synthesizer (address byte 0x4c), the transmitter (0x70) and `CTX`; what hangs on bus 1 is **unknown**: no shipped software addresses a device there by name.

| Control bits | Meaning | Status bits | Meaning |
|---|---|---|---|
| 7:0 | address or data byte | 7:0 | received byte |
| 8 | start (**inferred**) | 8 | acknowledge, 0 = acknowledged |
| 9 | transfer | 22 | busy: the bus is held, and must read 1 before a data byte |
| 10 | last byte of a receive (**inferred**) | 21:20 | a read failed if either is set |
| 11 | stop | | |
| 12 | send | | |
| 14:13 | force idle and force stop | | |

An external register write is three control words: `0x1300 | address`, `0x1200 | register`, `0x1a00 | value` (`odsyCompositorExternalWrite`, 0x1711bc0). The X module does not poll between them; `sting` polls the status.

Register 0x57 has the unit type in bits 31:28 (1 = USB-attached) and the port in bits 1:0 ([the compositor word](compositor-behaviour.md#the-compositor-word)); the test program expects 0. Registers 0x5a and 0x5b hold what the driver puts there, a board identifier or a USB unit number ([pipe identity](compositor-behaviour.md#how-the-x-module-drives-it)), so they are read-write storage (**inferred**) and the table's code 2 "read-only" reading is wrong for them. Whether a chip powers up holding the table defaults is **unknown**: no shipped software depends on it.

### `CCX` registers 0x5c to 0x67: pattern generator and signatures

- Register 0x5c: first pixel, 10 bits per component, red in bits 9:0, green 19:10, blue 29:20 (`hw_atpg_first_pixel`).
- Register 0x5d: pattern, 1 to 7: solid; inverted every 16 pixels; inverted every 16 lines; a stepped scramble every 16 pixels; the same every 16 lines; tile colours; ramp (**inferred**: `sting`'s software model of the output, `sw_atpg_create_frames`, 0x10022f40).
- Register 0x5e: ramp enables for red, green and blue in bits 0 to 2, step in bits 13:4.
- Registers 0x5f and 0x61 control the input and output signatures: clear with 0xf and 1, arm with 0xf0 and 2. Bits 3:0 of register 0x60 flag the four inputs' signatures valid; register 0x62 flags the output. `sting` waits a second after arming before it polls. Registers 0x63 to 0x66 hold the input signatures and 0x67 the output (`hw_crc_clear_ccx` to `hw_crc_collect_ccx`).
- A signature is a 16-bit shift register starting at 0: shift right, and XOR in 0xb400 when the bit shifted out XOR the next data bit is 1. Input data are the 8-bit components, low bit first; output data are 10-bit components, low bit first.
- On the third and fourth pixel of every four, `sting` reverses bits 9:2 of each output component before computing the signature (`p_ccx_output_fix_schem_screw_up`, 0x10036fc8), and narrows and reverses the data for `CTX` the same way: a wiring swap a model must reproduce for these signatures to match (**inferred**).

### `CTX` registers

`CTX_ID` reads 0x86b7. Registers 1 and 3 control the input and output signatures (clear 1, arm 2), bit 0 of registers 2 and 4 flags them valid, and 5 and 6 hold them (16 bits each, read-write). `hw_crc_collect_ctx` (0x1002479c) reads the output signature from number 0x67, a `CCX` number that the `CTX` table does not have.

### `CHIC` registers: flash and logic loading

The `CHIC_STATUS` bits and the register writes that load the logic, read and write the flash and reset the logic are under [Flash](compositor-behaviour.md#how-the-x-module-drives-it). The polls: a `CCX` load waits for bit 5 to rise and fall and then for bit 0 (`ccx_after_config_status`, 0x1003468c), a `CTX` load the same with bit 1, and a flash read waits for bit 3 and then bit 4 before each word (`read_compare_flash`, 0x10010250). The two version records are at flash address 0x1e0000 (`cmp_flash`, `read_flash_versions`).

## Reset values

No shipped software reads a register straight after power-on, so the chips' reset values are **unknown** apart from what the tests expect of an idle, loaded unit (**inferred** as values a model should give):

- `CCX_ATPG_RAMP` is 0x47 again after a `CCX` reset and a format download, which does not write it (`TEST_ccx_reset`, 0x10009488).
- `CHIC_STATUS` reads 0x1b: both images loaded, flash available, read word ready.
- `CTX_ID` reads 0x86b7, register 0x57 reads 0 on a directly attached unit at port 0, and the signature status registers read 0 before an arm.
- `CCX_ATPG_FIRST_PIXEL` and `CCX_ATPG_OP_MODE` have table defaults 0x3fffffff and 1 that no test compares.

### CCX register table (chip address bytes 0xaa / 0xab)

The register numbers, access directions and non-zero defaults of this table, except register 0x51 (code 0, written by no shipped software read), are in [registers.toml](registers.toml). The kernel and the X module write registers 0x5a and 0x5b, so the "read-only" reading of code 2 fails for them ([port identity](#ccx-registers-0x55-to-0x59-two-wire-master-and-port-identity)).

90 named registers of 257 records.

| Register | Number | Label | Code | Reading of the code | Default value |
|---|---|---|---|---|---|
| `CCX_VTC_VID_CNT` | 0x0 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CLK_CNT` | 0x1 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_LINE_COUNT` | 0x2 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_LINE_TYPE` | 0x3 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_LINE_LENGTH` | 0x4 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CSYNC_EDGE0` | 0x5 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CSYNC_EDGE1` | 0x6 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CSYNC_EDGE2` | 0x7 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CSYNC_EDGE3` | 0x8 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CSYNC_EDGE4` | 0x9 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CSYNC_EDGE5` | 0xa | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CSYNC_EDGE6` | 0xb | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CBLANK_EDGE0` | 0xc | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CBLANK_EDGE1` | 0xd | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CBLANK_EDGE2` | 0xe | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_CBLANK_EDGE3` | 0xf | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_ACT_VID_EDGE0` | 0x10 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_ACT_VID_EDGE1` | 0x11 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_VBLANK_EDGE0` | 0x12 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_VBLANK_EDGE1` | 0x13 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_HSYNC_EDGE0` | 0x14 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_HSYNC_EDGE1` | 0x15 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_FIELD_EDGE0` | 0x16 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_VSYNC_EDGE0` | 0x17 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_VSYNC_EDGE1` | 0x18 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_THSYNC_EDGE0` | 0x19 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_THSYNC_EDGE1` | 0x1a | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_HMASK_EDGE0` | 0x1b | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_HMASK_EDGE1` | 0x1c | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_PLLEN_EDGE0` | 0x1d | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_PLLEN_EDGE1` | 0x1e | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_GLOBAL_EDGE0` | 0x1f | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_SPARE5_EDGE0` | 0x20 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_SPARE5_EDGE1` | 0x21 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_VTC_SPARE5_EDGE2` | 0x22 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_F0_X` | 0x23 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_F1_X` | 0x24 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_F2_X` | 0x25 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_F3_X` | 0x26 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_F0_Y` | 0x27 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_F1_Y` | 0x28 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_F2_Y` | 0x29 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_F3_Y` | 0x2a | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_TILE_SPARE0` | 0x2b | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_TILE_TILE_SPARE1` | 0x2c | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_GAMMA_PROGRAM` | 0x2d | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_GAMMA_WRITE_ALL` | 0x2e | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_GAMMA_WRITE_RED_LUT` | 0x2f | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_GAMMA_WRITE_GREEN_LUT` | 0x30 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_GAMMA_WRITE_BLUE_LUT` | 0x31 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_GAMMA_LOAD_CNT` | 0x32 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_GAMMA_READ_RED_LUT0` | 0x33 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_RED_LUT1` | 0x34 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_RED_LUT2` | 0x35 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_RED_LUT3` | 0x36 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_GREEN_LUT0` | 0x37 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_GREEN_LUT1` | 0x38 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_GREEN_LUT2` | 0x39 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_GREEN_LUT3` | 0x3a | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_BLUE_LUT0` | 0x3b | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_BLUE_LUT1` | 0x3c | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_BLUE_LUT2` | 0x3d | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_GAMMA_READ_BLUE_LUT3` | 0x3e | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_PFD_CONTROL` | 0x40 | established | 0 | not exercised by the register tests; written by the X module (genlock) | 0x0 |
| `CCX_PFD_HI_PATTERN_LO` | 0x41 | established | 0 | not exercised by the register tests; written by the X module (genlock) | 0x0 |
| `CCX_PFD_HI_PATTERN_HI` | 0x42 | established | 0 | not exercised by the register tests; written by the X module (genlock) | 0x0 |
| `CCX_PFD_LO_PATTERN_LO` | 0x43 | established | 0 | not exercised by the register tests; written by the X module (genlock) | 0x0 |
| `CCX_PFD_LO_PATTERN_HI` | 0x44 | established | 0 | not exercised by the register tests; written by the X module (genlock) | 0x0 |
| `CCX_VERTICAL_RESET_CONTROL` | 0x50 | established | 0 | not exercised by the register tests; written by the X module (genlock) | 0x0 |
| `CCX_VERTICAL_RESET_ASYNC_DELAY` | 0x51 | established | 0 | not exercised by the register tests; no shipped software read writes it (code 0 reads as not implemented, **inferred**) | 0x0 |
| `CCX_DAC_CONFIG_DAC_CONFIG` | 0x53 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_I2C_CONTROL_LINK4` | 0x55 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_I2C_CONTROL_LINK5` | 0x56 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_I2C_PORT_ENUM` | 0x57 | established | 1 | read-only; read and compared with default | 0x0 |
| `CCX_I2C_STATUS_LINK4` | 0x58 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_I2C_STATUS_LINK5` | 0x59 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CCX_NIC_0` | 0x5a | established | 2 | not exercised by the register tests; read-write (inferred: the kernel writes it and reads it back) | 0x4b484837 |
| `CCX_NIC_1` | 0x5b | established | 2 | not exercised by the register tests; read-write (inferred: the kernel writes it and reads it back) | 0x3639 |
| `CCX_ATPG_FIRST_PIXEL` | 0x5c | established | 5 | read-write; written with random data, read back and compared | 0x3fffffff |
| `CCX_ATPG_OP_MODE` | 0x5d | established | 5 | read-write; written with random data, read back and compared | 0x1 |
| `CCX_ATPG_RAMP` | 0x5e | established | 5 | read-write; written with random data, read back and compared | 0x47 |
| `CCX_CRC_INPUT_CTRL` | 0x5f | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_CRC_INPUT_STATUS` | 0x60 | established | 1 | read-only; read and compared with default | 0x0 |
| `CCX_CRC_OUTPUT_CTRL` | 0x61 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CCX_CRC_OUTPUT_STATUS` | 0x62 | established | 1 | read-only; read and compared with default | 0x0 |
| `CCX_CRC_INPUT_0` | 0x63 | established | 5 | read-write; written with random data, read back and compared | 0x0 |
| `CCX_CRC_INPUT_1` | 0x64 | established | 5 | read-write; written with random data, read back and compared | 0x0 |
| `CCX_CRC_INPUT_2` | 0x65 | established | 5 | read-write; written with random data, read back and compared | 0x0 |
| `CCX_CRC_INPUT_3` | 0x66 | established | 5 | read-write; written with random data, read back and compared | 0x0 |
| `CCX_CRC_OUTPUT` | 0x67 | established | 5 | read-write; written with random data, read back and compared | 0x0 |

### CTX register table (chip address bytes 0xac / 0xad)

7 named registers of 256 records.

| Register | Number | Label | Code | Reading of the code | Default value |
|---|---|---|---|---|---|
| `CTX_ID` | 0x0 | established | 1 | read-only; read and compared with default | 0x86b7 |
| `CTX_CRC_INPUT_CTRL` | 0x1 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CTX_CRC_INPUT_STATUS` | 0x2 | established | 1 | read-only; read and compared with default | 0x0 |
| `CTX_CRC_OUTPUT_CTRL` | 0x3 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CTX_CRC_OUTPUT_STATUS` | 0x4 | established | 1 | read-only; read and compared with default | 0x0 |
| `CTX_CRC_INPUT` | 0x5 | established | 5 | read-write; written with random data, read back and compared | 0x0 |
| `CTX_CRC_OUTPUT` | 0x6 | established | 5 | read-write; written with random data, read back and compared | 0x0 |

### CHIC register table (chip address bytes 0xd4 / 0xd5)

13 named records of 257: 11 registers and 2 dummy entries (see the note below the table).

| Register | Number | Label | Code | Reading of the code | Default value |
|---|---|---|---|---|---|
| `CHIC_FLASH_START_ADDR` | 0x0 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_FLASH_START` | 0x1 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_FLASH_STOP` | 0x2 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_FLASH_WRITE_DATA` | 0x3 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_FLASH_READ_DATA` | 0x4 | established | 2 | not exercised by the register tests; read-only (inferred from the register being a read-back) | 0x0 |
| `CHIC_STATUS` | 0x5 | established | 1 | read-only; read and compared with default | 0x1b |
| `CHIC_CONFIG_CCX` | 0x6 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_CONFIG_CTX` | 0x7 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_STOP_CONFIG` | 0x8 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_MASTER_RESET` | 0x9 | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_CCX_RESET` | 0xa | established | 4 | not exercised by the register tests; write-only (inferred from the register being a load or control) | 0x0 |
| `CHIC_DUMMY_WRITE` | 0xff | established | 3 | not exercised; dummy write address | 0x0 |
| `CHIC_DYMMY_READ` | 0x100 | established | 1 | read-only; read and compared with default | 0x0 |

The last two CHIC rows are the table's records 255 and 256, not registers: a one-byte register field cannot address 0x100, and `DYMMY` is the table's own spelling. They are dummy entries the tests use to exercise the bus (the write-only dummy and the read-compared dummy); that reading is **inferred** from the names.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [CCX](#ccx-register-table-chip-address-bytes-0xaa--0xab), [CTX](#ctx-register-table-chip-address-bytes-0xac--0xad) and [CHIC](#chic-register-table-chip-address-bytes-0xd4--0xd5) tables |
| reset values | Unknown: the values of most registers at power-on; no shipped software or published source depends on them ([what the tests expect](#reset-values)); would be settled by decoding the logic images |
| bring-up sequence | [probe and bring-up](compositor-behaviour.md#probe-and-bring-up), [the format load](compositor-behaviour.md#how-the-x-module-drives-it) and the logic load under [CHIC](#chic-registers-flash-and-logic-loading) |
| interrupts | Not applicable: no table has an interrupt status or mask register, and the drivers poll (**inferred**) |
| DMA and descriptor formats | Not applicable: registers are reached only by two-wire transfers, and no table has an address or descriptor register (**inferred**) |
| byte order | [register access on the wire](compositor-behaviour.md#where-it-sits-and-how-it-is-reached) (least significant byte first) |
| error behaviour | [How a register is accessed](#how-a-register-is-accessed) and the status bits of the [two-wire master](#ccx-registers-0x55-to-0x59-two-wire-master-and-port-identity) and [CHIC](#chic-registers-flash-and-logic-loading) |
| timing and ordering | [Tiles](#ccx-registers-0x23-to-0x2c-tiles) (commit), [the load order](compositor-behaviour.md#how-the-x-module-drives-it) and [CHIC](#chic-registers-flash-and-logic-loading) (polls) |
| revision differences | Unknown: whether registers differ between the two hardware editions or logic image versions ([revisions](compositor-behaviour.md#revisions)); would be settled by decoding images of both |
| software expectations | [Register fields](#register-fields) and [how the X module drives it](compositor-behaviour.md#how-the-x-module-drives-it) |
| pixel formats and arithmetic | [Gamma table](#ccx-registers-0x2d-to-0x3e-gamma-table) and [pattern generator and signatures](#ccx-registers-0x5c-to-0x67-pattern-generator-and-signatures) |
| algorithms | [Signatures](#ccx-registers-0x5c-to-0x67-pattern-generator-and-signatures) and the [pixel-clock search](compositor-behaviour.md#how-the-x-module-drives-it) |
| errata and driver workarounds | [Signature bit order and the CTX read](#ccx-registers-0x5c-to-0x67-pattern-generator-and-signatures) and [probe and bring-up](compositor-behaviour.md#probe-and-bring-up) |
| board wiring | [Where it sits and how it is reached](compositor-behaviour.md#where-it-sits-and-how-it-is-reached) and the buses of the [two-wire master](#ccx-registers-0x55-to-0x59-two-wire-master-and-port-identity) |

Checklist: complete

## Cold read

Last read at 88d5f44dff79 on 2026-12-28: 7 gaps fixed, 8 hardware-only, 2 model approximations listed below. The model is `sgi-odyssey` (QEMU `sgi-origami` b9ee65669ee1), which has no compositor. Fixed: the direction of 0x5a and 0x5b, the background and pattern-generator fields of register 0, the two-wire master's bits, the gamma and signature sequences, the route to `CTX`, the video-timing write formats and the reset values the tests expect. Hardware-only, or readable from the logic images: power-on values, what an absent board puts on the wire, unlisted register numbers and longer transfers, the gamma control bits, the video-timing constants, the genlock pattern words, the devices on bus 1, and differences between editions.

- A refused address byte on 0xaa and 0xab stands in for an absent board.
- No register file: 0xac and 0xd4 transfers, like the other addresses, acknowledge and read zero.
