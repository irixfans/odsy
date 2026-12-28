# Board memory: address units, the start-up layout and the allocation request

Release IRIX 6.5.30m, IP30 `odsy_brdmgr.o` (`odsyConfigFb`) and `odsy_pmm.o` (`odsyMMinit`, `mm_init_freespace`, `odsy_mm_obj_new`, `odsy_mm_reserve`, `odsy_mm_commit`, `mm_get_extent`, `mm_check_enode`), the N32 `libGLcore.so` senders named below, and the IRIX 6.5.7 standalone library read from the IRIX source tree (its board-memory header and source and its board-manager source), restated in our words. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. The 6.5.7 library is the older and simpler memory manager of the same family, so it supports a layout the 6.5.30m binary was checked against, not a fact about the 6.5.30m allocator's internals. Written for a driver author who places window, texture and pixel buffers in board memory himself.

Also searched as: V6, V8, V10, V12, VPro, Odyssey, BUZZ, board memory size, memory layout, SDRAM size, SDRAM address map, SDRAM bank, row and column, memory chip, `sdram_xlateToBoardID`, board memory map, frame buffer placement, framebuffer start address, tile, tiling, pixel byte order, `MMalloc`, `odsyConfigFb`.

## Short answer: where the size and layout of V12 board memory come from

- **Size.** The board reports it: the strap word at board +0x106c, bits 31:30 (0 is 32 MB, 1 is 64 MB, 2 is 128 MB, 3 is a 32 MB board that is programmed like 128 MB), with bank count in bit 29 and CAS latency in bit 28 ([README.md](README.md#the-strap-word-at-board-0x106c)). The kernel reads it once at attach and keeps megabytes at board record +252. The V12 reads 128 MB, 4 banks, CAS 3. **established** (6.5.30m kernel; the IRIX 6.5.7 standalone source decodes the same bits; published `odydiags` and PROM prints for a V12).
- **Layout.** Software decides it, not the board: `odsyConfigFb` lays out the command FIFO, frame buffer, overlay and window-id buffer, accumulation buffers and the free zone from the screen size and depth, in the table below, and the memory manager places every other object in the free zone. **established** for the layout. Where each byte of a pixel sits in the memory chips is [below](#where-a-pixels-bytes-sit-in-the-memory-chips), as SGI's diagnostic computes it. The software has one layout for A and B boards and for 32 and 128 MB; no per-revision difference is known.

## Units

- **Pixel size is bytes per pixel, not bits. established.** The allocation request's pixel-size byte must be 2, 4, 8, 16 or 32 (`odsy_mm_obj_new` rejects anything else; the 6.5.7 library says the same and calls the field `bpp`). The frame buffer's depth argument is 8, 16 or 32 in the same unit, and its depth code is log2(bytes) - 1: 2, 3 or 4 (`odsyConfigFb`, [display/README.md](../display/README.md)).
- **A tile is 16 x 16 pixels, so 256 x bytes per pixel: 512 bytes at 2 bytes per pixel, 8 KB at 32. established.**
- **A board address is counted in 16-byte units, and 512 bytes is the unit of every extent and size. established** by three sites that agree: the 6.5.7 source turns a tile number into an address by shifting left 9 and a linear byte offset by shifting that left 4; `mm_init_freespace` turns the memory size in MB into extents with `size << 20 >> 9`, so one extent is 512 bytes; `odsy_mm_commit` stores the extent's start times 32 as the object's location, which is the same quantity in 16-byte units. The memory manager's size arguments in [driver-functions.md](../../software/kernel/driver-functions.md) use this 512-byte extent (the diagnostic text "failed attempt to get %d free 2Bpp tiles" names it too); an object's size field is the tile count of its pixel size times the 2-byte-tile ratio (a left shift of 0 to 4 for 2 to 32 bytes).
- **inferred.** Location fields are 29 bits of these 16-byte units wherever a drawable or level descriptor carries them ([opengl/opengl.md](../../software/opengl/opengl.md): block 0x017 words 0 and 3 and level word 0 keep their top three bits for other use). A 29-bit field of 16-byte units spans 8 GB; the board's memory size (in MB, board record +252, from the strap that `odsyGatherInfo` decodes) is far below it.

## The layout `odsyConfigFb` makes, and what is reserved

Memory from address 0 up, set when the frame buffer is configured (`gfP_OdsyBRDMGRconfigFb`, private ioctl 27, 52-byte request) and, with an 8-bit depth at 1280 x 1024, at start-up. **established** (`odsyConfigFb` of 6.5.30m, [driver-functions.md](../../software/kernel/driver-functions.md), and the 6.5.7 `odsyConfigFb` with its start-up diagram).

| Region | Starts at | Size | Notes |
|---|---|---|---|
| Command FIFO | 0 | 128 KB (256 tiles of 512 bytes, 16 tiles of 8 KB) | fixed; the register 0x6b1 value 256 is this count ([interrupts-fifo-reset.md](interrupts-fifo-reset.md)) |
| Frame buffer | the next multiple of 4 tiles of 8 KB (so 128 KB) | `ceil(width/16)` columns, rounded up to even, times `ceil(height/16)` rows, in 8 KB tiles for depth 32, half that (rounded up) for 16, a quarter (rounded up) for 8 | one object for the whole screen; the scan-out base 0x2801, pitch 0x2807 (columns) and depth 0x2809 are written from it. Its start, 8192 in 16-byte units (128 KB), is set by `odsyMMinit` and only rounded by `odsyConfigFb` |
| Overlay and window-id buffer | the next 4-tile multiple | 2 bytes per pixel: the same tile count over 16, rounded up | scan-out base 0x2800 |
| Coarse Z | the next 4-tile multiple | zero in 6.5.30m and 6.5.7 (the slot is cleared) | nothing allocated |
| Accumulation buffers | the next 4-tile multiple | none, two or four buffers (request word +12 = 0, 1, 2), 8 bytes per pixel each, a quarter of the frame buffer's 32-byte tile count each | per-buffer start words from +1632 of the board record. Buffer `i` starts `floor(i * tiles / 4)` 8 KB tiles into the region, with no 4-tile rounding between buffers |
| Free zone | the next 4-tile multiple | the rest of the memory | pixmaps, textures, imaging scratch and pixel buffers, all by `MMalloc` below |

- **Worked case, established as arithmetic.** 1280 x 1024: 80 columns x 64 rows = 5120 tiles; frame buffer at depth 32 is 5120 tiles of 8 KB = 40 MB, at depth 8 it is 1280 tiles = 10 MB; the overlay buffer is 320 tiles = 2.5 MB; each accumulation buffer is 1280 tiles = 10 MB. A request whose end, in bytes, reaches the memory size is refused with no register written (6.5.30m: a severity 4 log and result -1).
- **What is reserved at the start. established** for the command FIFO. **inferred** for the memory manager's own figure: `odsyMMinit` stores 8192 at record +216 (and at +488 and +624), and `mm_init_freespace` takes the budget as memory size in extents less that figure divided by 32, which is 256 extents of 512 bytes = 128 KB, the command FIFO exactly. The binary never names the reservation; the equality of the numbers is the basis. 8192 is only the value `odsyMMinit` starts with: the word is the same one `odsyConfigFb` later overwrites with the end of the screen regions (next bullet). The other two 8192 stores, at +488 and +624, are the location words of the frame-buffer and overlay objects.
- **What keeps `MMalloc` out of the screen regions: the free node starts after them. established** (IP30 6.5.30m `odsy_init.o`, `odsy_brdmgr.o`, `odsy_pmm.o`). The memory manager's record is embedded in the board record at +872 (`odsy_init.o` passes board +872 to both `odsyMMinit` and `odsyInitMM`; the free-list head `odsyInitMM` clears at board +2512 is memory-manager +1640). So the manager's +216 word is board +1088. `odsyConfigFb` ends by storing the end of the last region it laid out, rounded up to a 4-tile multiple and in 16-byte units, at board +1088. `mm_init_freespace` reads that word as the reserved start: the one free node begins at the word shifted right by 5 (extents) and runs to the end of memory. It is not split afterwards, and no code removes the regions from it. The store sits in a branch delay slot, so it also happens when the request is then refused for reaching past the memory size. `mm_init_freespace` is called from `odsy_mm_reserve` each time the manager's count of live reservations (+4860, board +5732; cleared by `odsyInitMM`, decremented by `odsy_mm_release`) becomes 1, so the node is rebuilt from the then-current +1088 word whenever nothing was reserved before. **inferred** from that call site: a frame buffer reconfigured while reservations are live leaves the old node in place until the count has dropped to zero and risen again. With the initial 8192 in +216 (no `odsyConfigFb` yet) the node would start at the command FIFO's end, 256 extents, which is what the earlier reading of this page took as the only case.
- **No allocation is made for a GL window. established.** `odsyBindDrawable` gives a window the screen's own buffer set: the frame buffer, the overlay, an empty coarse Z slot and the accumulation buffers ([opengl.md](../../software/opengl/opengl.md#kernel-side-gfp_odsymakecurrent)). The X module likewise builds block 0x017 for 2D drawing from the frame-buffer and overlay start words that `odsyConfigFb` returns ([xsgi/odyssey-so-reads.md](../../software/xsgi/odyssey-so-reads.md)), and a window's front and back buffers are picked by per-window-id bits ([display/README.md](../display/README.md)). `gfP_OdsyMakeCurrent` computes no address. Pixmaps, textures and pixel buffers are the objects that allocate.
- **A window's depth and stencil need no memory of their own. inferred.** They are a 4-byte field inside each frame-buffer pixel ([measured.md](../buzz/measured.md#8-where-a-windows-fields-sit-in-the-pixel-read-libglcore)): bytes 0-3 of a single-buffered 8-byte window, bytes 8-11 of a double-buffered 8:8:8:8 window, which takes 16 bytes. So the frame buffer must be configured with at least the visual's bytes a pixel, and it is tiled as the colour is: 16 x 16 pixels, `ceil(width/16)` tiles a row rounded up to even.

## The allocation request (`MMalloc`, private ioctl 1, 72 bytes in and out)

The 40-byte description at request offsets 12 to 51 is the object's attribute set. Offsets and meanings **established** from `__glOdysseyCreatePMObj`, `AllocateGfxMemForTexture` and the kernel's `odsy_mm_obj_new`/`odsy_mm_obj_alloc`; field names are the 6.5.7 library's (`type`, `bpp`, offsets `ox`, `oy`, `oz`, extents `dx`, `dy`, `dz`, strides `stride_s`, `stride_t`), matched to the offsets by the order `odsy_mm_obj_new` copies them.

| Request offset | Field | Value a caller sends |
|---|---|---|
| 0 | -1 | |
| 4 | group (share group member) id | -1 for a new group, else the id a previous call returned |
| 8 | halfword: slot in the group's table of 16 objects (below 16) | the caller's fourth argument; 0 from every caller read |
| 12 | type byte | 3 pixel buffer, 4 image texture, 20 detail texture, 6 scratch (colour table, accumulation); any other type is refused with 12 (`odsy_mm_reserve`). The texture sender sends 20 for target 0x8095 and 4 for every other target |
| 13 | bytes per pixel | 2, 4, 8, 16 or 32; textures send `2 << c` for the size code `CalcTexelSizes` returns |
| 16, 20, 24 | offsets of the image inside its first tile, per axis | `(16 - border) & 15`, 0 with no border |
| 28, 32, 36 | extents in pixels, border included | the first at most 65536; all nonzero |
| 40 | tiles per row (`stride_s`) | 0 lets the kernel choose; else at least `ceil((dx + ox)/16)` rounded up to even |
| 44 | tiles per slice (`stride_t`) | 0 lets the kernel choose; else at least rows times `stride_s` |
| 52 | 0 in; flag word out, bit 1 set when the location at 56 is valid | |
| 56 | location out: the extent start times 32, in 16-byte units | stored only once the object is placed |
| 64 | halfword out: entry index | |

- **Note on the offsets.** The table gives request offsets, which are the description's offsets plus 12. [driver-functions.md](../../software/kernel/driver-functions.md) and [opengl/opengl.md](../../software/opengl/opengl.md) give the same fields relative to the description: type at +0, bytes per pixel at +1, tile offsets at +4, +8 and +12, extents at +16, +20 and +24, strides at +28 and +32. `odsy_mm_obj_new` copies them to object words +16 (bytes 0 to 3), +20, +24, +28, +32, +36, +40, +44 and +48 in that order.
- **Arithmetic. established.** Tiles per row: `ceil((dx + ox)/16)` rounded up to even. Tiles per slice: `ceil((dy + oy)/16)` times that. Tiles in the object: tiles per slice times `(dz + oz)`. The object's reserved size in extents is that tile count shifted left by 0 to 4 for 2 to 32 bytes per pixel, rounded up to a 16 KB multiple (32 extents) when it is 16 KB or more. A smaller caller-supplied stride than the minimum is refused (the 6.5.30m object logs and returns 0).
- **Placement. established.** `mm_get_extent` takes the first free extent that is at least the size and whose start, rounded up to an alignment of 2, 4, 8, 16 or 32 extents chosen by the pixel size, still leaves room; it refuses a node where a neighbour of a different pixel size would share a 32-extent block with either end (`mm_check_enode`), splits the node, and on failure evicts other objects (three passes, never a pixel buffer in the first two) before giving up. The alignment is `1 << (shift + 1)` extents, where the shift comes from a five-byte table in the `.data` of `odsy_pmm.o` (reached through the small-data pointer at gp-30720) indexed by the pixel-size byte at object +17: pixel sizes 2, 4, 8, 16 and 32 give shifts 0 to 4. So the alignments are 2, 4, 8, 16 and 32 extents, which is 1 KB, 2 KB, 4 KB, 8 KB and 16 KB for pixel sizes of 2, 4, 8, 16 and 32 bytes (**established** from `mm_get_extent` at text line 6346 and `mm_check_enode` at 7088 of the IP30 listing). The neighbour rule uses blocks of 32 extents (16 KB).
- **Residency. established.** `MMalloc` only reserves budget (`odsy_mm_reserve`: the object's size against the memory budget, the host-lockable-page limit and a per-type share-group budget); `MMmakeResident` (ioctl 3, 8 bytes: the low and high slot of a range) calls `mm_get_extent` for every object in the range and restores a backing copy. A level descriptor or drawable descriptor may carry the location only after that call has stored it at request offset 56.

## What the memory is, what reaches it, and how a pixel is stored

- **The memory is the board's own SDRAM, with a fixed start-up layout. established (published prints, strap decode).** The PROM prints "On board sdram size: 128 Mb" and CAS and bank counts for V12-class boards, decoded from the strap word at +0x106c ([README.md](README.md), "How the IP35 PROM labels the strap fields"), and the kernel sizes its budget from that figure (`mm_init_freespace`, above). The regions in the layout table are at fixed places; only the free zone after them is handed out by `MMalloc`. It is not unified host RAM: the 16 KB host pages the kernel allocates (`kvpalloc`) are backing copies and DMA page lists for objects, not the board's memory. A backing copy is filled by a row-by-row DMA from the object's board address when it is evicted and written back to the board when it is made resident again (`odsy_mm_obj_xfr_bs`, [driver-functions.md](../../software/kernel/driver-functions.md)); no mapping ties the two. **established.**
- **No window gives the CPU access to board memory. established for the windows, inferred for the absence of other paths.** The eight windows `gf_OdsyMapGfx` hands a client ([buzz/README.md](../buzz/README.md), "Where `gf_OdsyMapGfx` places each window") are two command ports, the PIO registers, the context-save doorbell, one page at +0x200000, the eight-page read-back of display address space at +0x220000 and the display FIFO. None addresses the frame buffer, overlay or any object. Pixels reach the planes through command-FIFO bursts and the DMA engine ([buzz/rectangle-write.md](../buzz/rectangle-write.md), [dma/README.md](../dma/README.md)), which the board converts, and the X module's 2D paths are command streams ([opengl/opengl.md](../../software/opengl/opengl.md)). So no shipped software writes plane memory from the CPU, and a model that updates its planes only while it interprets commands, DMA and copies observes nothing a guest can contradict. Routes tried: the window table above, the kernel's attach path, the X module's drawing routines as read in the repository. The inference is a negative over code read, not a scan of every store in every binary.
- **Field order inside a pixel.** What the host sends is the wire order (**inferred** from the public driver, as [buzz/rectangle-write.md](../buzz/rectangle-write.md) grades it): a 32-bit pixel in a rectangle write has red in bits 7:0, green in 15:8 and blue in 23:16 (the public OpenBSD driver's `ri_rpos` 0, `ri_gpos` 8, `ri_bpos` 16), the ABGR-bytes format code. The byte offsets of a window's fields inside its frame-buffer pixel are in [buzz/measured.md](../buzz/measured.md). Nothing the host can read shows the order the board stores, so a model may store pixels as it likes if every DMA, copy and read converts to and from the wire orders.

## Where a pixel's bytes sit in the memory chips

`odydiags` (Internal Support Tools 2.7, the 6.5.15 build in [irix-files.md](../../references/irix-files.md)) carries SGI's translation from a screen position to a memory chip, a word in that chip and a bank name, used to name the failing part: `sdram_select_chip` (0x10534830), `sdram_addr_in_chip` (0x10535320), `sdram_WriteRollFBXY` (0x105359c0) and `sdram_xlateToBoardID` (0x10535ff0). The rules below are **established** as what that code computes: a formula written from it matched the shipped routines, run under an emulator, on 1,800 random cases over all five pixel sizes, 2 and 4 banks and 32, 64 and 128 MB. That the board's silicon places data the same way is **inferred**: it is SGI's own field diagnostic, but it is not a read of a board. The routines take the size and bank count and no board revision.

Inputs: pixel `(x, y)`, pixel size `B` in bytes, surface base `A` in 16-byte units, pitch `P` in tiles. Bit 0 is the lowest; `x4` means bit 4 of `x`.

- **16 chips, each with 32-bit words.** A chip holds a sixteenth of the board's memory. An 8-byte pixel is four 16-bit lanes in four chips; `x` and `x + 1` share the four words, even `x` in the first two bytes of each.
- **Pixels over 8 bytes are stored as 8-byte planes.** `n = max(1, B / 8)`. Byte `i` of a pixel is in plane `h = n - 1 - floor(i / 8)`, lane `c = floor((i mod 8) / 2)`. So the first 8 bytes of a 16-byte pixel are in plane 1 and of a 32-byte pixel in plane 3.
- **Plane tile number.** `T = floor(A / U) + P * (n * floor(y / 16) + h) + floor(x / 16)`, where `U` is 32, 64 or 128 for `B` = 2, 4, and 8 or more (a 16 x 16 tile of one plane, 512 bytes, 1 KB or 2 KB). The planes of a 16- or 32-byte surface are therefore alternate tile rows.
- **Chip.** `2c XOR (8 * x1) XOR (a * x2) XOR (b * x3) XOR (15 * (x4 XOR y1)) XOR y0`, with `(a, b)` = (2, 4) for `B` = 2, (4, 2) for `B` = 4 and (4, 6) for `B` of 8 or more.
- **Column, 8 bits.** `y` bits 3:1 in bits 2:0; the low `k` bits of `T` above them (`k` = 5, 4, 3 for `B` = 2, 4, and 8 or more); then `x3` in bit 7 for `B` = 4, or `x` bits 3:2 in bits 7:6 for `B` of 8 or more.
- **Bank and row.** `bank = (T >> k) mod banks`, `row = T >> (k + log2(banks))`.
- **Address in the chip.** 32-bit word `column + 256 * row + bank * (chip bytes / 4 / banks)`; byte `2 * (x mod 2) + (i mod 2)` in that word.

What follows from the rules (**inferred**): a 4 x 2 block of 8-byte pixels takes one word from each of the 16 chips, 512 bits. One row of one bank across the 16 chips is 16 KB, which is the 32-extent block the memory manager will not share between pixel sizes (the column rule differs by pixel size). The diagnostic's text that a 4-byte pixel's components 0-1 and 2-3 are in different chips agrees. Its interactive translator says it does not take 16-byte pixels, so that case rests on the routines alone.

`sdram_xlateToBoardID` names the chips:

| Chip | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|---|
| SDRAM bank name | 7_B | 5_B | 7_A | 5_A | 3_B | 1_B | 3_A | 1_A |

| Chip | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 |
|---|---|---|---|---|---|---|---|---|
| SDRAM bank name | 6_B | 4_B | 6_A | 4_A | 2_B | 0_B | 2_A | 0_A |

## What stays unknown

- **Whether the board places bytes as the diagnostic computes,** and which physical part each bank name is. **Would settle it:** a board's memory parts and their wiring (a photograph with datasheets), or a diagnostic log from a board with a known failed part.
- **Why the 6.5.30m allocator aligns 32-byte pixels to 16 KB** when the 6.5.7 library uses an 8 KB unit. **Would settle it:** the board's memory controller description.
- **What the board does with a surface base at or past its memory** (a 29-bit base in 16-byte units reaches 8 GB). No shipped software reads an outcome. **Would settle it:** drawing with such a base on a board and reading memory back.
- **What memory holds after reset.** No shipped software is known to depend on it. **Would settle it:** reading memory on a board before anything writes it.

The screen's own objects need no further read. `odsyConfigFb` (IP30 6.5.30m `odsy_brdmgr.o`) records in each the width and height in pixels, one slice, pitch in tiles, tile rows (not rows times pitch, as `MMalloc` objects hold) and start address, with pixel size B for the frame buffer, 2 for the overlay and 8 for each accumulation buffer. Slot 0 is the frame buffer, slot 1 the overlay, slot 2 (coarse Z) stays empty and slots 3 to 6 are the accumulation buffers (**established**).

## Behaviour checklist

| Item | Answer |
| --- | --- |
| register map | the scan-out entries are in [the layout table](#the-layout-odsyconfigfb-makes-and-what-is-reserved); board registers in [board-registers.md](board-registers.md) |
| reset values | memory contents after reset are [unknown](#what-stays-unknown) |
| bring-up sequence | [the layout `odsyConfigFb` makes](#the-layout-odsyconfigfb-makes-and-what-is-reserved) |
| interrupts | not applicable |
| DMA and descriptor formats | [the allocation request](#the-allocation-request-mmalloc-private-ioctl-1-72-bytes-in-and-out) and [dma/README.md](../dma/README.md) |
| byte order | [where a pixel's bytes sit](#where-a-pixels-bytes-sit-in-the-memory-chips) |
| error behaviour | refused layouts and requests in [the layout](#the-layout-odsyconfigfb-makes-and-what-is-reserved) and [the allocation request](#the-allocation-request-mmalloc-private-ioctl-1-72-bytes-in-and-out) |
| timing and ordering | not applicable |
| revision differences | one mapping for all four boards, by size and banks |
| software expectations | [units](#units) |
| pixel formats and arithmetic | [what the memory is, what reaches it and how a pixel is stored](#what-the-memory-is-what-reaches-it-and-how-a-pixel-is-stored) |
| algorithms | [where a pixel's bytes sit](#where-a-pixels-bytes-sit-in-the-memory-chips) |
| errata and driver workarounds | none known for memory placement |
| board wiring | chip numbers and bank names [above](#where-a-pixels-bytes-sit-in-the-memory-chips) |

Checklist: complete

## Cold read

Read at ffccaa18 on 2026-12-28 against the QEMU `sgi-origami` model at b9ee65669ee1. 3 gaps fixed (chip and address mapping, the frame buffer's start, the screen objects' contents).
- A model needs the size, the surface units (16-byte base, pitch in tiles, pixel size), tiles of 16 x 16 and a conversion at every entry and exit. Its row-major tile layout is its own choice: nothing maps board memory to the CPU, and no shipped software is known to read a surface back with another surface's geometry or pixel size.
- The memory manager runs in the guest kernel; a model implements none of it.
- Hardware only: silicon agreement with the diagnostic's mapping, the 16 KB alignment's reason, a base past memory, and contents after reset.
