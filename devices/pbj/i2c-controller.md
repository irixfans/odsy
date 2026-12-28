# PB&J two-wire (I2C) master controller

Two identical bus masters sit in the PB&J display address space: port 0 ("main", 0x2780 control, 0x2781 status) and port 1 ("option", 0x2740 control, 0x2741 status). The clock parts, the monitor channel, the compositor and the dual-channel option board all hang off them; the driver routines are the same for both ports.

Also searched as: PB&J I2C, two-wire bus, TWI, I2C master, DDC, DDC2B, DDC2AB, EDID bus, I2C main port, I2C option port, `PBJ_I2C`, 0x2740, 0x2780, I2C clock select, bus recovery, I2C slave mode.

Register definitions: `registers.toml` (`i2c_opt_ctl`, `i2c_opt_data`, `i2c_main_ctl`, `i2c_main_data`).

Sources: the IP30 6.5.30m `odyssey.a` members `odsy_i2c.o` (every routine of the object), `odsy_ddc.o` (`odsy_i2cPLLRegWrite`, `odsy_i2cPLLRegRead`) and `odsy_brdmgr.o` (`odsy_LoadDCD2Regs`, `odsy_initDCD2DAC`, `odsyLoadTimingTable`). The IP35 `odsy_i2c.o` differs in 228 instruction lines, all of them `lw` displacements into the board record (for example the start-up word at record -19352 on IP30, -19328 on IP35), so the controller sequence is the same. `odyssey.so` never touches the controller: it sends the kernel the two-wire request ioctl (number 33) and `gfP_OdsyBRDMGRi2ccmd` runs it through `odsy_i2c_cmd`. The IRIX source for the 6.5.7 PROM and standalone graphics library carries the same controller routines and names the fields. The `odydiags -i2c` test drives the registers directly ([video and sync hooks](../display/video-sync-hooks.md)). The published diagnostic reference (108-0314-003) only confirms that a test drives the clock part's two-wire bus ("I2C Bus Test", error 003007 "Timed out waiting for i2c idle or wait").

## Access

- **Write.** The driver keeps one 32-bit shadow word per port (board record +0x8614 port 0, +0x860c port 1) and pushes the whole word as a 64-bit display-FIFO store at board +0x400000: high word 0x30000001 | (display address << 14), low word the shadow. **Established** (`odsy_i2c_start`, `odsy_i2c_sendbyte` and the rest, same store sequence in all).
- **Read.** A word load at board +0x220000 + 8 x address, the first word of the slot, not the second. Every read is preceded by a display-FIFO fill wait (level 13, 14 or 15, the routine's own constant) so queued writes land first. **Established**. Whether the second word of the slot also carries data: **unknown**. All 17 loads of an I2C register in `odsy_i2c.o` (IP30 and IP35 alike) take the first word and none the second, and the standalone library's register-by-address read macro indexes the window at 8 bytes an address from its start, the same first word; every other register the kernels read from the window (0x2482, 0x2483, 0x26c0, 0x2701, the genlock words) is read at the second word. So each class works on a real board at one half, and no code reads one address at both. The 6.5.7 standalone library reads both I2C registers at the first word too. A read of one I2C status register at +4, or of 0x2701 at +0, would settle it.
- A control read-back refreshes the shadow before a transfer; the driver never reads the control register to learn anything but its own last write, so it has to return the word last written (**inferred**).

## Control register (write)

| Bits | Name | Meaning | Rating |
|---|---|---|---|
| 7:0 | data | address byte (7-bit address << 1, bit 0 set for a read) or data byte to send | established |
| 8 | start | send a start condition with the byte; the driver clears it in the shadow straight after the push so it is not repeated | established |
| 9 | xfer | a byte phase is in progress; set with the byte, cleared in the stop phase | established |
| 10 | nack | the acknowledge bit the master puts on the bus after a received byte (0 acknowledges, 1 refuses); set while the last byte of a read is being received. The IRIX 6.5.7 standalone library calls it the send-acknowledge field | established (that source) |
| 11 | stop | send a stop condition | established |
| 12 | send | the byte in bits 7:0 is sent as master (cleared for a receive) | established |
| 13 | force_stop | forces the stop state; set by the slave-receive entry, cleared before ordinary pushes. The standalone library names it the force-stop bit | established (that source) for the name, inferred for the effect |
| 14 | force_idle | forces the controller idle; pulsed at the start of a transfer and by the reset routine. The standalone library names it the force-idle bit | established (that source) for the name, inferred for the effect |
| 15 | sda_out | data line level driven by software. Set by the bus recovery before it pulses the clock ([below](#bus-recovery-and-the-monitor-probe)) | established (that source for the name, `odsy_i2cProbe2b` for the use), inferred for the effect |
| 16 | scl_out | clock line level driven by software, toggled by the bus recovery | established (same), inferred for the effect |
| 17 | slave_en | slave-receive mode (`odsy_i2c_becomeSlaveRecv`); the standalone library names it the slave-mode enable | established (that source) |
| 24:18 | slave_addr | the controller's own 7-bit address in slave mode; the driver loads 80 (0x50), the DDC2AB host address | established (that source and `odsy_i2c_becomeSlaveRecv`) |
| 31:25 | | no shipped code or source names or sets them | unknown |

## Status register (read)

| Bits | Name | Meaning | Rating |
|---|---|---|---|
| 7:0 | rx_data | last received byte (stored by every receive routine) | established |
| 8 | nack | acknowledge bit of the last byte sent; set means not acknowledged (`odsy_i2c_recv_ack` waits for it to equal the wanted value, the Denali write treats it set as a failure); an address with no device behind it should leave it set (inferred from I2C) | established |
| 9 | done | the last word's work has finished. The driver polls it after a byte, after a stop (with control bit 9 clear) and after a force stop, so each of those must set it; it must read clear from the write until then | established for the polls, inferred for the clearing |
| 13:10 | state | the controller's current state; reads 0 or 10 when the controller will take another word (`odsy_i2cReset` loops until it does, and `odydiags` allows 300 microseconds after each word). The diagnostic reference's error 3007 is a timeout waiting for "idle or wait", so one value is probably idle (0) and the other waiting between bytes (10). Only those two values are ever tested; the encoding of the others is **unknown** (see Unknown) | established that the field is the current state (standalone library), inferred that 0 and 10 are idle and wait |
| 17:14 | next_state | the controller's next state, same encoding; no shipped code reads it | established for the field (standalone library's diagnostic print), unknown for the values |
| 18 | sda_in | level of the data line | established (that print) |
| 19 | scl_in | level of the clock line | established (that print) |
| 20 | err_20 | clock error; the slave-receive routines and the single-byte receive return an error when it or bit 21 is set | established (standalone library's field name and print) |
| 21 | err_21 | data error | established (same) |
| 22 | busy | bus busy; set after a start, clear after a stop | established |
| 23 | abnormal_stop | abnormal stop; no kernel routine tests it | established for the field (that print), unknown for its trigger |
| 27:24, 31:28 | cur_slave, next_slave | current and next slave state; no kernel routine reads them | established for the fields (that print), unknown for the values |

## Clock divider

There is no divider field in the two registers. The two clock selects are in the host-interface control word at display address 0x2700: the timing load (`odsyLoadTimingTable`, IP30 .text 0x3c4c; `hif_ctl`) puts bits 2:0 of timing word 212 (the format files' `ODY_DDCClockSpeed`) in bits 14:12 and bits 2:0 of word 216 (`ODY_I2CClockSpeed`) in bits 17:15. **Established.** Display register 0x2b00 holds the display-bus clock code `ODY_DCBClockSpeed` n, giving a clock of 266 MHz / (8 x 2^n) (the format compiler's rule).

**The main port is clocked from bits 17:15, the option port from bits 14:12. Inferred**, from two things that agree. The monitor probe on the main port writes 5 into bits 17:15 and leaves 14:12 alone ([below](#bus-recovery-and-the-monitor-probe)), and the standalone library's default timing table, which lists an option-port select before a main-port select, matches words 212 and 216 in that order. The start-up word 0x0006d3e0 and that default table give both ports code 5.

The same word carries the port enables. The standalone library's start-up sets fields it names for a main-port enable, a main-port power enable and an option-port enable among five one-bit fields, and the start value has exactly five other bits set, 9:5. **Established** for the names and for the start value, **inferred** that those bits are those fields. The monitor probe sets bits 7 and 8 on its main-port path and bit 6 on its option path, so bit 6 is read as the option enable and bits 7 and 8 as the two main-port ones (**inferred**; which of 7 and 8 is the power enable is **unknown**).

The format compiler (`VPro_Board.def`, postprocess block, shipped in the install) picks the codes so that DCB clock / divisor stays below 0.400 MHz (I2C speed) and 0.100 MHz (DDC speed):

| Code | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| I2C divisor | 20 | 24 | 48 | 96 | 192 | 384 | 768 |
| DDC divisor | 20 | 24 | 28 | 96 | 192 | 384 | 768 |

**Established** as the compiler's arithmetic; that the hardware divides the DCB clock by these numbers is **inferred**. The tables differ at code 2 (48 against 28): one is a slip, and the software does not say which. At the start-up settings (DCB clock divided by 8, code 5) the arithmetic gives an SCL of about 87 kHz, or roughly 105 microseconds for a byte and its acknowledge (**inferred**).

## One register write (clock part)

`odsy_i2cPLLRegWrite(port, reg, value)` with the 7-bit device address `A` held in the port record byte +32. The clock-part path uses port 1 (board +0xb408, the option port); `odsyLoadTimingTable` stores 0x26 or 0x58 there first. Waits are written as "pass limit x delay"; a timeout or a not-acknowledge ends in the reset sequence below and the routine returns 1.

1. **Start** (`odsy_i2c_start`, address byte `A << 1`, acknowledge expected). Wait for FIFO level 14; set bit 14; push. 20 microseconds. Wait level 15; clear bits 14 and 13; push. 20 microseconds. Wait level 13; read the control and status registers back into the shadows. Put the address byte in bits 7:0; set bits 8, 9 and 12; clear bits 11 and 13; push; clear bit 8 in the shadow. Then poll status bit 9 (done), 800 passes x 100 microseconds (80 ms, timeout code 2), then poll status bit 8 for 0 (acknowledged), 400 passes x 100 microseconds.
2. **Register number** (`odsy_i2c_sendbyte`, stop flag 0). Poll status bit 22 (busy) for 1, 400 x 100 microseconds. Wait level 15; clear bits 13, 14, 8 and 11; set bits 12 and 9; put the register number in bits 7:0; push. Poll bit 9 (800 x 100 microseconds). Wait level 15; read the status; fail if bit 8 is set.
3. **Value** (`odsy_i2c_sendbyte`, stop flag 1). Same as step 2 with the value, then: wait level 15; clear bits 13, 14, 8 and 9; set bit 11; push; poll bit 9 again (800 x 100 microseconds).
4. **Failure** (`odsy_i2cReset`). Run the stop routine (set bit 13; clear 14, 9, 8 and 11; push; poll bit 9; read the status and control back), zero the shadow, set bit 14 and push, then loop with no pass limit: wait 10 microseconds, wait level 15, read the status, until bits 13:10 read 0 or 10. Clear bit 14; push.

The `odydiags -i2c` test builds the same words by hand on the option port: 0x1300 + 2 x address to start, 0x1200 + register, 0x1a00 + value to write with a stop, or 0x1300 + 2 x address + 1 for a repeated start and 0x0e00 to receive one refused byte with a stop. **Established** as that tool's expectation.

A register read (`odsy_i2cPLLRegRead`) is the same start, register number, then a second start with `(A << 1) | 1` and `odsy_i2c_long_recvbyte` with acknowledge flag 0 and stop flag 1: clear bits 12 and 8, set bit 10 (refuse acknowledge; the flag 1 form clears it), push, wait for done, take the byte from status bits 7:0 (only if the busy bit is still set), then set bit 11 (stop) and push again. Other callers (compositor, Denali, Rainier) shorten the poll limit to 133 x 100 or 200 microseconds and skip the start routine's idle pulse; their sequences are in `software/kernel/driver-functions.md`.

All of the above is **established** for what the driver writes, reads and waits for; the hardware effect of each bit is **inferred** from I2C protocol and the driver's use, because no register in this block has a published description.

## Receiving several bytes

For a run of bytes (`odsy_i2c_read_comp_reg4`, the monitor probe, `odsy_i2cPLLSeqRegRead`) the driver pushes the receive word once, with bit 10 clear, and then only polls done and takes the byte for each byte but the last: `odsy_i2c_short_recvbyte` writes nothing. Before the last byte it sets bit 10 and pushes again. **Established** (the loop in `odsy_i2c_read_comp_reg4` was followed in the assembly). So the controller clocks further bytes without another write and done has to drop and set again for each. What releases the next byte (the status read, or the controller running on at bus speed) is **unknown**.

## Bus recovery and the monitor probe

Before reading a monitor's identification block, `odsy_i2cProbe2b` (6.5.30) reads 0x2700 and changes the port's bits. **Established** (IP30 `odsy_ddc.o`):

| Port | Change to the 0x2700 word |
|---|---|
| main | set bit 11, then clear bits 17:15 and set bits 7, 8, 15 and 17 (clock select 5) |
| option | set bits 6 and 10 |

It then sets sda_out (control bit 15), clears scl_out (bit 16), and pulses bit 16 nine times at 10-microsecond steps, the usual way to free a slave stuck mid-byte, leaving bit 16 set. It writes 0x2700 back with bits 11:10 clear and starts the read (segment pointer at address byte 0x60, then 0xa0, offset 0, 0xa1, 128 bytes, up to four attempts). Bits 11 and 10 are on only while software drives the lines, so they are read as handing the main and option lines to bits 15 and 16 (**inferred**). The probe in the 6.5.7 source does none of this: it starts at 0xa0 directly.

## Devices on the two ports

| Port | Devices (address byte, or 7-bit address where marked) |
|---|---|
| main | monitor identification at 0xa0/0xa1 with its segment pointer at 0x60; DDC2AB monitor at 0x6e; the controller itself as slave at 7-bit 0x50 |
| option | clock part at 7-bit 0x26 or 0x58; dual-channel card parts at 7-bit 0x1f, 0x5c and 0x17, and its two monitor channels; compositor at 0xaa to 0xad and 0xd4/0xd5, its identity store at 0x52; breakout box at 0xee/0xef |

**Established** from the driver for each; see [display](../display/README.md), [DM5 option](../display/dm5-option.md) and [compositor behaviour](../compositor/compositor-behaviour.md). The compositor is reached over the main port only when the option-card probe was skipped. The IP35 digital-output parts are also on a two-wire port; which one is not recorded here.

## The DCD2 clock-part writes

`odsy_LoadDCD2Regs` (IP30 `odsy_brdmgr.o`; IP35 same sequence) runs when the board record's option halfword (+298) is 3. All writes are `odsy_i2cPLLRegWrite` on port 1. **Established**, read in full:

1. `odsy_initDCD2DAC`: device 0x1f register 3 = 0, then a run of DAC register writes (`setDACreg`) and a 256-entry ramp; the complete sequence is in [dcd2-dac-init.md](../../software/kernel/dcd2-dac-init.md).
2. Device 0x5c, registers 0 to 7 in order: the low byte of timing words 284, 288, 292, 296, 300, 304, 308, 312. Register 2 comes from word 292 and register 5 from word 304.
3. `odsy_usdelay(600000)`: 0.6 second.
4. Device 0x1f: register 5 from word 256, register 6 from word 260.
5. `odsy_reconfigDCD2FPLD`.
6. Device 0x17: registers 0 to 4 from words 264, 268, 272, 276, 280 (low byte), register 5 from the second byte of word 280.
7. When bit 4 of word 200 is clear: device 0x17 register 0x32 = 7.

Any failure logs the register number and aborts with 1. What these registers do in the parts is not read from software (see `display/README.md`).

## Unknown

- Reset values of both registers: no software reads them before writing, and whether the chip's hard or soft reset clears them is not shown. A read straight after power-on would settle it.
- What releases the next byte of a multi-byte receive (see [receiving several bytes](#receiving-several-bytes)), and when done and busy change within a byte. A status read sequence taken during a transfer, or the chip's datasheet, would settle it.
- The code-to-divisor table in hardware (code 2 is 48 or 28). Timing SCL at each code would settle it.
- State-field values other than 0 and 10, and the encodings of the next-state and slave-state fields. Routes tried: every state-field use in the two kernels' `odsy_i2c.o` (one shift-and-mask in `odsy_i2cReset`, compared with 0 and 10), `odydiags`, the 6.5.7 library (it prints the fields and never compares them) and the diagnostic reference. A state read taken during a transfer would settle them.
- What the controller does with a slave that stretches the clock or never answers, and what sets abnormal_stop and the two error bits. The chip's datasheet would settle it.
- Whether the second word of a read slot also carries the value, and whether control bits 31:25 do anything.
- Which of 0x2700 bits 7 and 8 is the main port's power enable, and which of bits 5 and 9 are the other two start-up fields. A shipped header naming the bit positions would settle it.

No shipped document names the controller or its register bits.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Control](#control-register-write) and [status](#status-register-read) registers, two per port; [clock selects](#clock-divider) in 0x2700 |
| reset values | [Unknown](#unknown) for both registers; the driver's start value of 0x2700 is 0x0006d3e0 |
| bring-up sequence | Enable the ports and set the clock selects in 0x2700 ([clock divider](#clock-divider)), read both registers into the shadows (`odsy_i2c_init_port_handle`), then [one register write](#one-register-write-clock-part) |
| interrupts | None: every routine polls the status register, and no interrupt source on the [board page](../board/interrupts-fifo-reset.md#the-interrupt-header-fields-source-by-source) is the controller (**inferred**) |
| DMA and descriptor formats | None: one byte per control word, moved by programmed I/O (**established** as software) |
| byte order | A 32-bit register read from the first word of its slot ([access](#access)); the wire is assumed to be standard I2C, most significant bit first (**inferred**); a compositor register travels least significant byte first |
| error behaviour | Acknowledge bit 8, error bits 20 and 21, abnormal_stop bit 23 ([status](#status-register-read)); the driver times out and runs [the reset sequence](#one-register-write-clock-part), whose wait for state 0 or 10 has no limit |
| timing and ordering | Writes queue in the display FIFO and each read waits for the FIFO first ([access](#access)); [byte time](#clock-divider); delays in [one register write](#one-register-write-clock-part) |
| revision differences | IP30 and IP35 6.5.30 sequences match. 6.5.22 differs only in delays ([compositor behaviour](../compositor/compositor-behaviour.md)). The 6.5.7 source polls done 499 times at 500 microseconds, pulses force_idle with 100-microsecond delays, sets stop in the same word as a final data byte, resets with three stops, and has no bus recovery. No difference between chip revisions is known |
| software expectations | [One register write](#one-register-write-clock-part), [receiving several bytes](#receiving-several-bytes), [probe](#bus-recovery-and-the-monitor-probe), [DCD2 writes](#the-dcd2-clock-part-writes) |
| pixel formats and arithmetic | Not applicable: the controller carries bytes |
| algorithms | [Clock divider](#clock-divider), [bus recovery](#bus-recovery-and-the-monitor-probe) |
| errata and driver workarounds | No chip erratum is known. The driver frees a stuck slave with nine clock pulses and reads the control register back before changing it |
| board wiring | [Devices on the two ports](#devices-on-the-two-ports) |

Checklist: complete

## Cold read

Last read at 9efae83e6c92 on 2026-12-28, against QEMU `sgi-origami` b9ee65669ee1 (VPro engine from the iris fork at 2ae6ead2513c): 3 gaps fixed (when done sets and clears, control read-back, what an absent device answers). The model was read, not run.

Hardware-only:

- Power-on values of the control and status registers.
- What releases the next byte of a multi-byte receive, and when done and busy change within a byte.
- The divider the hardware applies for each clock code.
- State values other than 0 and 10, and the next-state and slave-state encodings.
- Clock stretching, a silent slave, abnormal_stop and the error bits.
- Whether the second word of a read slot carries the value, and what control bits 31:25 do.
- The bit positions of the main power enable and the two other start-up fields in 0x2700.

Model approximations:

- A receive word is acted on only with control bit 10 set, so the acknowledged bytes of a multi-byte read are not clocked.
- Busy reads 1 always and done reads 1 once any non-zero word has been written; state, line levels and error bits read 0.
- Only address bytes 0xaa and 0xab are refused; every other address acknowledges, and only the clock parts at 0x26 and 0x58 hold registers.
- The bus recovery, slave mode and the 0x2700 clock selects have no effect.
- Both status words read 0x400000 at reset.
