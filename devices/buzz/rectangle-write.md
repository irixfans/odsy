# The shortest 32-bit rectangle write, by PIO and by DMA

Also searched as: VPro or Odyssey pixel upload, host-to-board image transfer, `glDrawPixels`, `XPutImage`, PIO and DMA image draw, transfer header `0x4570`, image burst, `odsyDrawImagePIO`, `SendPixelsAsUserPIO`, DMA pixel header.

What a client sends to put a rectangle of 32-bit pixels on a board that is already running (microcode loaded, command FIFO configured, 1280 x 1024 scan-out: [the PROM hand-off](../../software/firmware/prom-board-handoff.md)). The PIO sequence is the one OpenBSD's text console runs on real hardware, restated for a rectangle; the field readings come from the IRIX senders. Labels: **established** (IRIX code read, address given), **inferred** (a public driver does it and works; not proof of the board's contract, [buzz/README.md](README.md) section 11), **unknown**. The three labels are those of [AGENTS.md](../../AGENTS.md). All words are 32-bit stores to the command FIFO port at board +0x110000 unless stated. Words are listed as `value` with the class-1 layout of [BUZZ.h](BUZZ.h) section 1 (bits 9:0 id, 13:10 operand count, bit 14 primitive bit).

A 32-bit pixel is one word, red in bits 7:0, green in 15:8, blue in 23:16, bits 31:24 zero (OpenBSD `ri_rpos` 0, `ri_gpos` 8, `ri_bpos` 16 for depth 32). That is "ABGR bytes": format 0xc, type 2 in the IRIX format and type codes ([pixel-paths.md](pixel-paths.md), "Host-to-board table"). **inferred** from the public driver, and **established** that IRIX's colour code 0xc is ABGR.

## By PIO

Per rectangle of width W, height H at (x, y). OpenBSD passes y counted from the top of the screen; the kernel textport sends `height - y + 1` ([BUZZ.h](BUZZ.h), "Textport primitives"), so the orientation follows the transform state each driver sets before drawing, not the PROM's (**inferred**).

1. **Wait for room.** Poll status0 (+0x1064) until bit 17 (command FIFO below low water) is set. OpenBSD does this once per flush, just before it queues the settle words (steps 2, 9 and 10), and writes the words in between with no check; it times out after one second of 1-microsecond polls. **inferred** from the public driver; the bit is **established** ([BUZZ.h](BUZZ.h) `STATUS0_CFIFO_LW`).
2. **State, then settle.** `0x00010405`, `0x00002400` (block 0x005, which step 10 puts back to `0x2000`); the colour word `0xc580cc08` with operands `0, 0, 0`; then block 0x053, `0x00011453` with `2, 0, 0, 0, 0`. IRIX sends the block 0x053 word with five operands from its context before every image draw ([opengl.md](../../software/opengl/opengl.md), "The X module's image paths"); the values OpenBSD sends are the ones it was tested with. OpenBSD also fills the glyph cell with a solid quad (begin, quads, colour, four `0x8080c800` vertices, end, quick settle) just before this step, and a rectangle write leaves it out: neither IRIX sender draws a quad before its image (**established**, `odsyDrawImagePIO` in [the X module reading](../../software/xsgi/odyssey-so-reads.md) and the library sender in [pixel-paths.md](pixel-paths.md)). **unknown:** whether that quad matters with OpenBSD's shorter state set; no software distinguishes it, and drawing on a board without the quad would settle it. Then the full settle: `0x00010443`, `0xfa`, two `0x00010046`, `0x00010019`, `0x00010443`, `0x96`, four `0x00010046`, `0x00010443`, `0xfa`, two `0x00010046`. **inferred** from the public driver.
3. **Select the microcode entry.** `0x2900812f` (sequencer register 0x29 = 0x12f, the routine entered by the ten-operand block below). **established** ([ucode/buzz_routines.md](../../software/ucode/buzz_routines.md), "How a command word reaches a routine").
4. **Begin.** `0x00014400`, `0x0000000a` (primitive begin, type 10).
5. **Destination.** `0xcf80a92f` followed by ten IEEE single words: `0, 0, 0, 0, x, y, 0, x + W, y + H, 0`. Operands 4 and 5 are one corner, 7 and 8 the opposite corner, 6 and 9 the depth (zero when depth testing is off). **established** for the operand roles in IRIX's DMA image path ([opengl.md](../../software/opengl/opengl.md), "The raster position and the depth of a glDrawPixels image"); the exact words are **inferred** from OpenBSD.
   Host row 0 lands at the first corner and rows step toward the second, columns likewise; the far corner is exclusive; a window's origin and clip list apply. The library exchanges the two y values for a window so that GL's bottom-up rows come out right (**inferred**, [pixel-paths.md](pixel-paths.md), "Image-write corner order").
6. **Anchor vertex.** `0x8080c800`, `0`, `0` (Vertex2 integer at the origin).
7. **The two unnamed set-up words, first form.** `0x00004570`, then operand A, then `0x00000071`. A = `0x0f00104c` for ABGR bytes.
8. **Rows.** For each of the H rows, the same pair in its row form, then the pixels: `0x00004570`, row operand R, `0x00000071`, then bursts: a lead word `0x00014011 | (n << 10)` followed by n pixel words, n at most 14 in OpenBSD; IRIX sends up to 16 words a burst with the count field `words - words / 16`, so 15 for 16, repeated until the row is done. R = `0x0fd1104c` for a row of 16 pixels or less in OpenBSD. For rows wider than 16 pixels, and for the header that follows a short burst, see "Rectangles wider than 16 pixels" below.
9. **End.** `0x00014001`, then the quick settle (`0x00010443`, `0xfa`, two `0x00010046`).
10. **Restore.** OpenBSD puts the entry register back and clears block 0x053: `0x290080d6`, `0x00011453`, five zero operands, `0x00010405`, `0x00002000`, settle. **inferred** from the public driver.

### What the fields are

- **established** (`odsyDrawImagePIO`, `odyssey.so` 6.5.30m, 0x167e5b4 to 0x167ee00, and `SendPixelsAsUserPIO`, libGLcore 0x0d9b9680; see [pixel-paths.md](pixel-paths.md)): the word `0x4570` is block id 0x170 with one operand; operand bits 4:0 are the format code and 8:5 the type code copied from the image header's word 7 (here format 0xc, type 2), bit 12 is always set, bit 16 and bits 23:20 appear in the per-row form, bits 18:17 hold the pad `(4 - row end address) & 3` (zero for whole words), and bits 27:24 the burst count field. The lead word's id (bits 9:0) is the per-visual format record's word 6 and its count is in bits 13:10.
- **The format record's id for 32-bit colour.** **established:** 0x11, the id of every 12-, 15- and 24-bit TrueColor and DirectColor visual (records 28 to 43 of the 53-entry table at `odyssey.so` 0x017373e0; 0x10 is the 8-bit colour-index id, 0x12 the 30-bit id). OpenBSD's lead word `0x00014011 | n << 10` is exactly id 0x11. The id picks the data port the burst is written to: 0x10, 0x11 and 0x12 are **inferred** to be three pixel-data ports (index, 8 bits per channel, 10 bits per channel).
- **The two unnamed words.** Block 0x170 (word `0x4570`) takes the operand described above; the bare word 0x71 follows it in every sender found (OpenBSD, `SendPixelsAsUserPIO`, `odsyDrawImagePIO`), both for the first group and for every row. **inferred** (no software names either): 0x170 sets the transfer format for the data that follows, and 0x71 is a class-0 word (bit 14 clear, no operands, id 0x71) that starts the host-fed transfer, by analogy with class-0 word 0x2031, which starts the board's own pixel copy. Treat both as a fixed pair: send them verbatim, once for the first group and once per row. **unknown** what the board does if the count fields disagree with the pixels sent; only a test on a board would settle it.
- **The count fields.** OpenBSD sends 0x0f in bits 27:24 and 0x0d in bits 23:20 whatever the glyph width, and cuts a row wider than 14 into 14 pixels and the rest. IRIX computes the fields from the burst and remainder sizes (`n - (n >> 4)`, giving 15 for a 16-pixel burst). **inferred:** glyphs narrower than 13 pixels are drawn with a count of 13, so the board does not need an exact pixel count; whether it takes the count as an upper bound, which would cut a 14- to 16-pixel first burst to 13, or ignores it is **unknown**, and drawing a 16-wide glyph this way on a board would settle it. **established** for both senders' values.

### Rectangles wider than 16 pixels

**established** (both IRIX senders): IRIX never cuts a wide rectangle into 16-pixel cells. `odsyDrawImagePIO` (`odyssey.so` 0x167dbb0, destination block at 0x167e730 to 0x167e808) and the library's `__glOdysseyImageMovePixelsDMAtoGfx` (which calls `SendPixelsAsUserPIO`, libGLcore 0x0d9b9680) send one begin (type 10), one ten-operand `0xcf80a92f` block holding the whole W x H rectangle and one anchor vertex, then all H rows. OpenBSD's 16-pixel limit belongs to its glyph cell, not to the board. The only per-row rules are about how a row of W pixels is cut into bursts. For four-byte pixels (burst id 0x11, 16 pixels at most per burst):

1. **Once per rectangle**, before the first row: `0x00004570`, `0x0f00104c`, `0x00000071` (the first form from step 7 above).
2. **Full bursts**: for every 16 pixels of a row, `0x00017c11` (the lead word with count field 15, which stands for 16 words) and 16 pixel words. No header triple is repeated for them, in the first row or any later one.
3. **The remainder** r = W mod 16, when it is not zero: a new triple `0x00004570`, `0x0f01104c | r << 20`, `0x00000071` (bit 16 set, remainder in bits 23:20), then the lead word `0x00014011 | r << 10` and r pixel words. It follows the row's full bursts. Examples: r = 1, `0x0f11104c` and `0x00014411`; r = 8, `0x0f81104c` and `0x00016011`; r = 14, `0x0fe1104c` and `0x00017811`.
4. **A remainder of 15** cannot be written, because the four-bit count field would read 16. The sender then splits the row: first a triple with r = 8 and an 8-pixel burst, then the full bursts, then a triple with r = 7 and a 7-pixel burst. Order in the row is pixels 0 to 7, 8 to W - 8, then the last 7. The same special case is in both senders (`odsyDrawImagePIO` 0x167ef58 to 0x167ef78; the library's decompiled loop and instructions 0x0d9b9d68 to 0x0d9b9d84).
5. **A row of fewer than 16 pixels** is a remainder with no full bursts, so it carries its own triple before its one burst; a row of exactly 16 is one full burst and no triple. OpenBSD's constant `0x0fd1104c` matches the IRIX header only for r = 13.
6. Under burst id 0x12 (30-bit pixels) a burst is 8 pixels (lead `0x00016012`) and the remainder field counts words, twice the pixels left; four-byte pixels under id 0x10 go 16 to a burst with lead `0x00017c10`.

Worked streams, from running `SendPixelsAsUserPIO` for one four-byte row (`tools/pio_burst_trace.py`, which prints what the shipped code stores, not what the board does):

| W | words after the once-only triple (pixel runs as first..last) |
|---|---|
| 16 | `0x00017c11` P0..P15 |
| 17 | `0x00017c11` P0..P15, `0x00004570 0x0f11104c 0x00000071`, `0x00014411` P16 |
| 40 | `0x00017c11` P0..P15, `0x00017c11` P16..P31, `0x00004570 0x0f81104c 0x00000071`, `0x00016011` P32..P39 |
| 31 | `0x00004570 0x0f81104c 0x00000071`, `0x00016011` P0..P7, `0x00017c11` P8..P23, `0x00004570 0x0f71104c 0x00000071`, `0x00015c11` P24..P30 |

**The tool undercounts that piece.** For W = 31 it prints three pixel words (P0..P2) for the 8-pixel piece, not the eight in the table, because the emulated core skips the second pass of the unrolled loop at 0x0d9b9c30. The table's eight come from the instructions: the loop is set up with a count of eight (`li` 8 at 0x0d9b9d70 in libGLcore, and `li t0,8` at 0x167ef60 in `odyssey.so`) and the X module copies those words in the plain loop at 0x167ee08 to 0x167ee38. The headers, lead words, burst order and every other piece of the stream agree between the tool and the code; only this piece's data is short in the tool's output.

### One-byte rows

**established** as what the shipped library sends (`SendPixelsAsUserPIO` run under an emulator with header word 7 `0x50041`, colour index, one byte a pixel, burst id 0x10). Four pixels fill a word, the first in bits 31:24, and the host words go to the FIFO as they lie in memory. A burst is 16 pixels in four words (lead `0x00015010`) and the first-form operand is `0x0f001041`. The remainder triple counts pixels in bits 23:20, with bits 18:17 the number of unused bytes in its last word; those bytes are whatever follows in host memory. A remainder of 15 is not split: `0x0ff31041`, then four words with one pad byte.

A row that starts in mid-word is sent in two parts: first a triple and a burst for the pixels up to the word boundary, shifted to the top of one word with zeros below, then the rest of the row cut as above, its bursts copied into an aligned buffer. For W = 15 the second row starts at byte 15 and goes out as `0x0f171041`, one pixel, then `0x0fe51041`, 14 pixels. For W = 31 the second row is `0x0f171041` and one pixel, a 16-pixel burst with no triple, then 14 pixels behind `0x0fe51041`. So a count of 15 in bits 23:20 means 15 pixels here, although the same value in bits 27:24 stands for 16. **unknown:** how the board tells a count of 15 pixels from 16 (the pad bits or the row width would both serve); a test on a board would settle it.

Limits, all **established** as encodings in the senders: a lead word carries at most 15 as its count and 15 means 16 words; the header's remainder field is four bits; the first header's burst-length field is bits 27:24; the destination block and anchor are sent once, so a row count has no field of its own. There is no size check in either sender and their burst loops read no board register: the words stream out with no wait, and the throttle is the host's write credits ([kernel/kernel-flow-control.md](../../software/kernel/kernel-flow-control.md)). **inferred:** because the first-form header's bit 16 and remainder field are left over from the previous row's remainder when the next row's full bursts go out, the board takes each burst's length from its lead word and uses the header's remainder only for the burst that follows a header; OpenBSD, which repeats a header before every row, works the same way. **unknown:** what the board does with a destination block larger than the window or a negative corner; the senders never send one, because the X core and the library clip first, and only a test on a board would settle it.

### Solid fills of any size

**established** (`odsyPolyFillRectSolid` 0x1576270, `odsyDrawSolidRectsSingleBuffer` 0x1580da0; [opengl.md](../../software/opengl/opengl.md) "Rectangle fill"): the X module fills a list of boxes with one begin (`0x00014400`, 7), four integer vertices per box (`0x8080c800`, x, y) in the order (x1, y1), (x1, y2), (x2, y2), (x2, y1), and one end. It has no size test and cuts nothing: a box of any size is one quad, and the boxes of one call share the begin and end. Before them go the window descriptor (`0x1204b`), the buffer select (`0x10424`), the colour words, the plane-mask block (`0x11023`), and the raster operation (`0x10422`). The library's clear sends the same begin with the ten-operand form `0x8f80a944` instead of vertices, and the kernel's clear sends `0x8f80a92f` in bands of the caller's height, the first one ending at a multiple of 16 rows ([state-sequences.md](state-sequences.md), "Clear"). The 16-pixel cell is therefore the glyph path's: the kernel text port walks a bitmap in cells of at most 16 columns and bands of at most 64 rows, copying each cell's rows as halfwords into the stipple pattern blocks `0x04e` and `0x04f` ([software/kernel/driver-functions.md](../../software/kernel/driver-functions.md), `odsy_drawbitmap`); that a cell's width is limited by the halfword row is **inferred**. A driver that fills a box wider than 16 pixels sends one quad.

## By DMA

The DMA path moves an image through the same pipeline as the PIO path and needs the same board state (steps 2 and 3 of the PIO list, and the window and clip state IRIX sends before an image draw: blocks 0x04b, 0x053 and 0x022, [opengl.md](../../software/opengl/opengl.md)). On top of that it takes a host-memory descriptor and a kick.

1. **Descriptor.** One 128-byte entry per piece of at most 0x24000 bytes: a 32-byte header of eight words, then the page list, 8 bytes a page, at most twelve pages of at most 16 KB ([dma/README.md](../dma/README.md)).
   - word 0: bit 29 and the drawable code 0x10000010 for the bound draw drawable (0x10000019 for a read), bits 31:30 kept;
   - word 1: x in bits 15:0, y in 31:16; word 2: the description's +0x1c value in bits 11:0 (0x1000 sent as 1); word 3: width and height the same way as word 1;
   - word 4: bit 12 set, bits 18:16 the destination pixel-size code, 23:20 and 27:24 the field codes, bit 28 for a drawable, bit 31 front; a recorded X server upload to a 24-bit window used `0x8223305a`;
   - word 5: host row stride less the row bytes; word 6: row bytes;
   - word 7: format in bits 4:0 (0xc), type in 8:5 (2), host bytes per pixel code in 18:16 (1 for 4 bytes), and the driver's forced top byte 0x32 for a write (bits 29, 28 and 25); the recorded upload used `0x3201004c`.
   - bit 30 of word 7 is the caller's: the library sets it on every host-to-window write, and on the kernel's clipped path it means the first host row is the request's highest y ([pixel-paths.md](pixel-paths.md), "Image-write corner order");

   **established** for the field layout of the libGLcore and kernel builders ([pixel-paths.md](pixel-paths.md), "The header"; [kernel.md](../../software/kernel/kernel.md), "The MMxfr request"); the recorded words are an **inferred** trace of Xsgi, not code.
2. **Done flag.** Store 0x800 to +0x101c to clear the done flag. The kernel also sends `0x00010658`, `0x00120000` (block 0x258) after that store and before the first kick, but only for an op with flag bit 0 (the memory-manager path) whose header word 7 bit 27 is clear; the normal tagged transfer path does not send it. **established** (`odsyDMAOp`; [kernel.md](../../software/kernel/kernel.md), "128-byte entries").
3. **Kick**, one pair per entry: the two doublewords of [dma/README.md](../dma/README.md), "Kick, tag and address form".
4. **End of the request.** After the last kick, `0x00010a5a` with two operands: slot | 0x8000 and the tag `0x5a00 | (counter & 0xff)`. **established.**
5. **Wait.** Poll the halfword at the tag slot for the tag, or take the DMA interrupt for reads. **established** driver side; the board side is **inferred**.

What a DMA write needs and the PIO path does not: a drawable binding. The IRIX header names the bound draw drawable (word 0), which the kernel and library set up with block 0x017 and registers 0x608 to 0x60f at make-current ([opengl.md](../../software/opengl/opengl.md), "Drawable binding"). Word 0 may instead hold a board address, as the library's and kernel's memory-object transfers do. The kernel text port and OpenBSD draw by PIO only. A driver that has not bound a drawable should use PIO. **unknown:** whether a write to the bound-drawable code with no binding lands in the displayed buffer; no shipped software depends on it (routes tried: the library and kernel header builders, the kernel text port, the PROM hand-off, OpenBSD), and only a test on a board would settle it.

## Not covered

- What one 30-bit pixel holds is in the format tables of [pixel-paths.md](pixel-paths.md); the counting rules are above.
- The glyph path's block 0x043/0x046 settle counts and the 0x04e and 0x04f stipple blocks belong to the text path ([opengl.md](../../software/opengl/opengl.md)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [BUZZ register map](README.md#8-register-map): the command FIFO port, status0 (+0x1064) and the done flag (+0x101c) |
| reset values | The path assumes a board already set up ([the PROM hand-off](../../software/firmware/prom-board-handoff.md)); [reset values of drawing state](README.md#reset-values-of-drawing-state) |
| bring-up sequence | [Bring-up sequence](README.md#bring-up-sequence); the state a rectangle needs is [steps 2 and 3](#by-pio) |
| interrupts | PIO raises none; a DMA read takes the DMA interrupt ([by DMA](#by-dma), [../dma/README.md](../dma/README.md)) |
| DMA and descriptor formats | [By DMA](#by-dma) and [the header](pixel-paths.md#the-header) |
| byte order | A 32-bit pixel is red in the low byte; narrower pixels fill a word from the top ([one-byte rows](#one-byte-rows)); [64-bit stores](README.md#12-byte-order-of-64-bit-stores-to-the-fifo-ports) |
| error behaviour | Neither sender checks anything ([wider rows](#rectangles-wider-than-16-pixels)); [error behaviour](README.md#error-behaviour) |
| timing and ordering | [Step 1](#by-pio), the DMA tag in [by DMA](#by-dma) and [timing and ordering](README.md#timing-and-ordering) |
| revision differences | Pixel transfers with flag bit 3 are cut into 64-row (type A) or 128-row (type B) chunks ([V6 and V8 against V10 and V12](README.md#13-v6-and-v8-against-v10-and-v12)); the PIO sender read does not branch on the type |
| software expectations | This page; [pixel-paths.md](pixel-paths.md) |
| pixel formats and arithmetic | [Host-to-board table](pixel-paths.md#host-to-board-table) |
| algorithms | Burst cutting: [wider rows](#rectangles-wider-than-16-pixels) and [one-byte rows](#one-byte-rows) |
| errata and driver workarounds | None specific to this path is known; [errata](README.md#errata-and-driver-workarounds) |
| board wiring | None of its own: the host port is BUZZ's ([board page](../board/README.md)) |

Checklist: complete

## Cold read

Last read at ffccaa183e82 on 2026-12-28, against QEMU `sgi-origami` b9ee65669ee1 (VPro engine from the iris fork at 2ae6ead2513c): 5 gaps fixed (one-byte packing, rows starting in mid-word, box orientation, header word 2, row order by DMA). The model was read, not run.

Hardware-only:

- Whether the OpenBSD glyph quad matters to the image that follows it.
- What the board does with a count that disagrees with the pixels sent, including whether it bounds a burst.
- How the board tells a one-byte remainder of 15 from 16, and whether it drops row padding by count or at the row end.
- What it does with a box larger than the window or a negative corner.
- Whether a DMA write with no drawable bound reaches the displayed buffer.

Model approximations:

- A non-zero count in bits 23:20 bounds the first burst, so OpenBSD's constant 13 would drop a pixel of a 14- to 16-wide glyph.
- A count of 15 is read as 16 for one-byte pixels too, so the pad byte of a 15-pixel remainder is painted on the next row.
- A DMA write to the bound-drawable code goes to the current draw buffers whether or not a drawable is bound, bottom row first whatever bit 30 says.
