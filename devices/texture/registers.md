<!-- generated from devices/texture/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 f34d34038a7de3d135a664dacc97e3ef76bb2ad97c051984f9960bbe9bb60049 -->

# VPro (Odyssey) "Buzz" texture state: environment,

Texture state words of the Odyssey (VPro, BUZZ) command stream: environment, mode, LOD, offset and target blocks, and the opcodes that carry them.

Also searched as: TEXMODE, TEXMODE0 to TEXMODE6, TEXLOD, TEXENV, TEXOFFSET, texture environment colour, border colour, level of detail bias, detail texture, texture colour table upload, level descriptor, first level index, blocks 0x005, 0x006, 0x013, 0x016, 0x01b, 0x03e, 0x200 and 0x280.

The unit's behaviour checklist (reset, ordering, errors and the rest) is in [README.md](README.md#behaviour-checklist). Field rules in prose are in [texture-state.md](texture-state.md) and [texture-formats.md](texture-formats.md).

Command words. A FIFO word is 0x00010000 | opcode, and the opcode (the `OP_` constants) holds the operand count in bits 13:10 and the block number in bits 9:0 ([the command word grammar](../buzz/README.md)). A count field of 15, used by the table uploads, carries 16 operands.

| Opcode | Block | Operands, in order |
|---|---|---|
| `OP_TARGET` 0x0405 | 0x005 | `TARGET` |
| `OP_FIRSTLEVEL` 0x0406 | 0x006 | `FIRSTLEVEL` |
| `OP_TEXMODE` 0x1c16 | 0x016 | `MODE_W0` (size and detail), `MODE_W1` (S), `MODE_W2` (T), `MODE_W3` (R), sampler word ([`SAMPLER`](../buzz/registers.md#word-sampler-samplerword)), `MODE_W5` (border red and green), `MODE_W6` (border blue and alpha) |
| `OP_TEXLOD` 0x1013 | 0x013 | four `LOD` words: S bias, T bias, minimum LOD, maximum LOD |
| `OP_TEXENV` 0x141b | 0x01b | `ENV_W0` to `ENV_W4` |
| `OP_TEXOFFSET` 0x0c3e | 0x03e | three texture offset words, always 0: the only routine that writes their source zeroes it; their meaning is unknown |
| `OP_LEVEL` 0x0e80 + i | 0x280 + i | level descriptor i (0 to 63): words [`0` and `1`](../buzz/registers.md#word-texture_level_descriptor_0-texlevelw0), and word 2 (`LEVEL3D_W2`) |
| `COLTAB_A_BASE` + i, `COLTAB_B_BASE` + i | 0x200 + i, 0x210 + i | 16 colour-table words, i = 0 to 15 |
| `OP_DETAIL` + j | 0x240 + j | 16 detail function entries, j = 0 to 15 |

The post-filter scale and bias of `GL_SGIX_texture_scale_bias` go in the eight-word block 0x03b (`OP_SCALE_BIAS`): scale then bias for red, green, blue and alpha, each signed 3.12 in bits 15:0, so 0x1000 is 1.0 ([the post-filter block](../buzz/pixel-paths.md#the-post-filter-block-0x203b)). A detail entry holds its weight in bits 23:12 as an unsigned 0.12 fraction, entry i at LOD -i/32 ([the detail function table](texture-state.md#words-sent-for-the-detail-function-table-and-for-volume-mipmap-uploads)).

Cold read: last read at 15d864e24713 on 2026-12-28 against QEMU `sgi-origami` b9ee65669ee1 and its engine at iris fork 2ae6ead2513c: 7 gaps fixed, 9 hardware-only, 7 model approximations. Hardware-only, because no shipped software or published source decodes them: environment words 3 and 4; the three offset words; `MODE_W0` bit 30; bits 31:24 and 17 of `MODE_W1` to `MODE_W3` and the meaning of `wrap_aux`; `TARGET` bit 11; the board's use of the class and size code; offset codes 1 to 7; level word 1 bits 29 and 19:12; and what a mixed wrap draws. Model approximations: the model takes a stored border from `MODE_W6` bit 24 alone; ignores `wrap_aux`, offset codes and the offset words; applies `max_clamp` only under CLAMP; reads class 0 and 7 as RGBA and environment modes 0, 6 and 7 as replace; applies the alpha colour table only when sampler bits 22:18 read 24; builds further 3D levels after entry 0, which the library never describes; and resets the LOD limits to -15 and 15 and the scale to 1.0.

Unit `texture`, macro prefix `TEX`.
Default source: odsy binary analysis of the shipped GL library texture routines.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `CLASS` | 32 | established | odsy binary analysis of the shipped GL library texture routines |
| `COLTAB_A` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `COLTAB_B` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `ENV_W0` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `ENV_W1` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `ENV_W2` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `ENV_W3` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `ENV_W4` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `FIRSTLEVEL` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `FMT` | 32 | established | odsy binary analysis of the shipped GL library texture routines |
| `LEVEL3D_W2` | 32 | established | odsy binary analysis of the shipped GL library texture routines |
| `LOD` | 32 | established | odsy binary analysis of the shipped GL library texture routines |
| `MODE_W0` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `MODE_W1` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `MODE_W2` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `MODE_W3` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `MODE_W5` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `MODE_W6` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `OFFCODE` | 32 | established | odsy binary analysis of the shipped GL library texture routines |
| `SIZE` | 32 | established | odsy binary analysis of the shipped GL library texture routines |
| `TARGET` | 32 | unknown | odsy binary analysis of the shipped GL library texture routines |
| `WRAPAUX` | 32 | established | odsy binary analysis of the shipped GL library texture routines |

### Word `CLASS`

Texture class (the "Class" column of the [format table](texture-formats.md#the-table)): the component set the
environment sees, a 3-bit value stored in sampler word bits 25:23
([`SAMPLER.activation`](../buzz/registers.md#word-sampler-samplerword)). The library
returns it from the index and the OpenGL internal format the
application named, so the class cannot be derived from the index alone.
Established as the values returned; the names are inferred from the
formats that give each. The board's use of the field is unknown; a board draw
with fixed texel data and each class in turn would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `value` | established | none=0, alpha=1, luminance=2, luminance_alpha=3, intensity=4, rgb=5, rgba=6 | odsy binary analysis of the shipped GL library texture routines |  |

### Word `COLTAB_A`

One colour-table entry's red (bits 23:12) and green (bits 11:0), 12-bit
values. Upload `COLTAB_A_BASE` + i holds entries 16 i to 16 i + 15 in order. Bits
31:24 are kept from the library's record. See [the colour table](texture-state.md#texture-colour-table-and-the-0x3e00-and-0x3e10-uploads).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `kept` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:12 | `red` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 11:0 | `green` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `COLTAB_B`

One colour-table entry's blue (bits 23:12) and alpha (bits 11:0), 12-bit
values. Upload `COLTAB_B_BASE` + i holds entries 16 i to 16 i + 15 in order. Bits
31:24 are kept from the library's record. See [the colour table](texture-state.md#texture-colour-table-and-the-0x3e00-and-0x3e10-uploads).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `kept` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:12 | `blue` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 11:0 | `alpha` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `ENV_W0`

Environment mode. Values 0, 6 and 7 are never sent. The setter changes
bits 2:0 only; driver initialisation sets them to 2 (modulate).
`GL_PHASE_SGIX` is not an environment mode: it is a filter, and sets bit 17
of the sampler word.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:3 | `unwritten` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 2:0 | `mode` | established | replace=1, modulate=2, decal=3, blend=4, add=5 | odsy binary analysis of the shipped GL library texture routines |  |

### Word `ENV_W1`

Words 1 and 2 are the environment colour, four unsigned 12-bit channels: red
(word 1 bits 23:12), green (word 1 bits 11:0), blue (word 2 bits 23:12) and
alpha (word 2 bits 11:0). Each float is clamped to [0, 1], then converts to 0
for x <= 0 and otherwise to trunc(x * 4096) clamped to 4095. Bits 31:24 of
both words are never written by the colour stores. Mode add overwrites all four
channels with 4095, so both words carry 0xffffff. Established as what the
library sends.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `top` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:12 | `red` | established |  | odsy binary analysis of the shipped GL library texture routines; N32 libGLcore __glOdyim_TexEnvfv 0xd9d7d40 |  |
| 11:0 | `green` | established |  | odsy binary analysis of the shipped GL library texture routines; N32 libGLcore __glOdyim_TexEnvfv 0xd9d7d40 |  |

### Word `ENV_W2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `top` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:12 | `blue` | established |  | odsy binary analysis of the shipped GL library texture routines; N32 libGLcore __glOdyim_TexEnvfv 0xd9d7d40 |  |
| 11:0 | `alpha` | established |  | odsy binary analysis of the shipped GL library texture routines; N32 libGLcore __glOdyim_TexEnvfv 0xd9d7d40 |  |

### Word `ENV_W3`

Words 3 and 4 are always zero for OpenGL texturing: the initialiser
stores zero in both and no texture setter writes either. established as
what is sent. Their meaning is unknown. The image-transfer steps save
and restore the whole block as a copy, so they cannot change it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `bits` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `ENV_W4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `bits` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `FIRSTLEVEL`

First level descriptor index (block 0x006, one operand): bits 5:0 name the
level descriptor the texture unit reads as level 0. Activation writes 0; the
on-board mipmap builder writes 60 (`SCRATCH_LEVEL`) and restores the saved
word. Bits 31:6 have no writer and stay 0. Established as what the library
sends.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:6 | `unwritten` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 5:0 | `index` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `FMT`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `index` | established | a8=0, a8_alt=1, i8=2, i8_alt=3, l8=4, l8_alt=5, r3g3b2=6, r3g3b2_alt=7, a12=8, i12=9, l12=10, l8a8=11, rgba4=12, rgb5a1=13, l12a12=16, rgba8=17, rgb10a2=18, rgba12_move=32, rgba12=33, icc_rgb=48, icc_rgba=49 | odsy binary analysis of the shipped GL library texture routines |  |

### Word `LEVEL3D_W2`

Level descriptor word 2
([`TEXTURE_LEVEL_DESCRIPTOR_2`](../buzz/registers.md#word-texture_level_descriptor_2-texlevelw2)),
written for 3D targets as the base-2 ceiling of the slice tile count (0 for a
count below 2) and 0 otherwise. That the board takes its slice spacing from it
is inferred, as the only reading under which a later sample finds what an
upload wrote.

The library fills one level-table entry for a 3D target and does not change
the filter, so a mipmap filter code can reach the board with a single level
descriptor. The porting guide and a published patent say 3D mipmapping is not
implemented, so the board is inferred to read level 0 nearest or linear.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `slice_exp` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `LOD`

One of the four operands of `OP_TEXLOD`: two's complement with eight fraction
bits in bits 13:0, trunc(x * 256) & 0x3fff. The biases are clamped to
[-32, 31.996] and the limits to [-15, 15] (`LOD_LIMIT`); the maximum sent is
min(MAX_LOD, MAX_LEVEL - BASE_LEVEL). The defaults are 0x3100 (-15.0) for the
minimum and 0x0f00 (15.0) for the maximum. `GL_TEXTURE_LOD_BIAS_R_SGIX` never
reaches the board. Established as what the library sends
([BUZZ notes](../buzz/README.md)).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:0 | `value` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `MODE_W0`

Operand 0 of `OP_TEXMODE`.

Bits 14:10, 9:5 and 4:0 are the log2 of the base level's size on S, T and R,
border excluded: the level 0 size exponent less the base level, at least 0.

Bits 24:20 and 19:15 hold the log2 width and height of the detail texture's
level 0, border excluded, with no base-level subtraction. The library writes
them only for a detail magnification filter on a 2D target when the detail's
level-0 format index equals the primary's and its first level is not empty;
otherwise it sets the filter field to 1 (linear) and leaves them stale, so
they matter only while the sampler word carries magnification code 2, 3 or 4.
Established as library writes; that the board reads the detail size from them
is inferred.

detail_level (bits 29:25) is the detail level as a positive count,
min(-level, 15). detail_modulate (bit 31) is 1 for the modulate detail
function and 0 for add. Detail entries sit at the top of the level table
([detail size and entries](texture-state.md#detail-size-and-entries)). A new
texture object holds 0x08000000, so the field reads level 4 until the
application sets one, and bit 30 starts clear; no routine read writes bit 30.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `detail_modulate` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 30 | `bit30` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 29:25 | `detail_level` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 24:20 | `detail_log2_w` | inferred |  | odsy binary analysis of the shipped GL library texture routines |  |
| 19:15 | `detail_log2_h` | inferred |  | odsy binary analysis of the shipped GL library texture routines |  |
| 14:10 | `log2_s` | inferred |  | odsy binary analysis of the shipped GL library texture routines |  |
| 9:5 | `log2_t` | inferred |  | odsy binary analysis of the shipped GL library texture routines |  |
| 4:0 | `log2_r` | inferred |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `MODE_W1`

Operands 1, 2 and 3 of `OP_TEXMODE` are `MODE_W1` (S), `MODE_W2` (T) and
`MODE_W3` (R), with the same layout.

max_clamp (bits 16:0) is in whole texels: trunc(2^n * clamp), where n is the
level size exponent less the base level (at least 0) and clamp the per-axis
maximum-clamp parameter (default 1.0), so the default is the whole level size.
The conversion truncates and the 17-bit mask wraps. The
`GL_SGIX_texture_coordinate_clamp` specification defines the parameter as the
upper bound under `GL_CLAMP`; what the board does with it under other wraps
is unknown. wrap_aux (bits 23:18) is set with that axis's wrap mode (see
`WRAPAUX`); its meaning on the board is unknown. Bit 17 and bits 31:24 are
kept from the previous word and never named by a store.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `top` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:18 | `wrap_aux` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 17 | `bit17` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 16:0 | `max_clamp` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `MODE_W2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `top` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:18 | `wrap_aux` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 17 | `bit17` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 16:0 | `max_clamp` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `MODE_W3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `top` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:18 | `wrap_aux` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 17 | `bit17` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 16:0 | `max_clamp` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `MODE_W5`

Operands 5 and 6 of `OP_TEXMODE` (`MODE_W5`, `MODE_W6`) are the border colour,
four unsigned 12-bit channels: red and green in operand 5, blue and alpha in
operand 6, converted as the environment colour is (`ENV_W1`). A new texture
object holds 0 in both words, so the default is (0,0,0,0), which matches the
porting guide (007-4271-001 p. 18). Operand 6 bit 24 (`has_offset`) is set for
a texture whose level 0 has a border, the complement of sampler word bit 28.
Operand 5 bits 31:24 and operand 6 bits 31:25 are unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `top` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:12 | `red` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 11:0 | `green` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `MODE_W6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:25 | `top` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 24 | `has_offset` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 23:12 | `blue` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 11:0 | `alpha` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `OFFCODE`

Offset code, level descriptor word 1 bits 28:26. The mipmap builder stores 0
(its test for 2 never holds) and the pixel-to-texture move stores 0, or 2 for
one source pair that no traced caller supplies, so code 2 is inferred
unreachable in shipped software. Whether the board treats 1 to 7 differently
from 0 is unknown; drawing one texture with each code on a board would settle
it ([the offset code](texture-formats.md#the-offset-code-level-word-1-bits-2826-and-the-offset-flag-pair)).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `value` | established | none=0, code2=2 | odsy binary analysis of the shipped GL library texture routines |  |

### Word `SIZE`

Size code c (level descriptor word 1 bits 31:30, generated/c/buzz.h
TEXTURE_LEVEL_DESCRIPTOR_1.size_code): 0 for indices 0..15 and 48, 1 for 16, 17, 18
and 49, 2 for 32 and 33. The allocator books 2 << c bytes per texel;
the texture path and the pixel-to-texture move both send the same
quantity (log2 bytes per texel minus 1), inferred for the move's
every source object. Code 3 is never sent: the kernel's table accepts
element sizes of 16 and 32 bytes (codes 3 and 4) but no format row uses
them. Whether the board reads the field as a size, a
layout selector or ignores it is unknown. The booked bytes are an
upper bound for 2D textures (ICC levels book the full width while the
pitch halves it) and a contract for 3D slices (texture-formats.md, "Does anything on the
board side depend on the booked bytes per texel?").

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `code` | established | b2=0, b4=1, b8=2 | odsy binary analysis of the shipped GL library texture routines |  |

### Word `TARGET`

Active texture target (block 0x005, one operand). The word is shared with the
clip-plane and path-selection bits of the same block; only the target bits are
listed. The library sets bit 5 for a complete 3D texture, else bit 4 for a
complete 2D texture, else bit 3 for a complete 1D texture, and bit 10 with any
of them; with no complete texture on an enabled target it clears bits 5:3 and
11:10. Bit 11 is only ever cleared, so its meaning is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `bit11` | unknown |  | odsy binary analysis of the shipped GL library texture routines |  |
| 10 | `active` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 5 | `dim3` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 4 | `dim2` | established |  | odsy binary analysis of the shipped GL library texture routines |  |
| 3 | `dim1` | established |  | odsy binary analysis of the shipped GL library texture routines |  |

### Word `WRAPAUX`

The value that goes into bits 23:18 of an axis's `MODE_W1` to `MODE_W3` word
with each wrap code of the sampler word (0 repeat, 1 clamp to edge, 2 clamp,
3 clamp to border). Each axis is set on its own; the R setter sends repeat for
any target but 3D.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `value` | established | repeat_clamp=0, edge=1, border=63 | odsy binary analysis of the shipped GL library texture routines |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BORDER_MAX` | 0x1 | established | odsy binary analysis of the shipped GL library texture routines | largest GL texture border width, in texels |
| `COLOUR12_BITS` | 0xc | established | odsy binary analysis of the shipped GL library texture routines | width of a colour channel in the environment, border and table words |
| `COLOUR12_LANE_MASK` | 0xfff | established | odsy binary analysis of the shipped GL library texture routines | mask of one 12-bit channel |
| `COLOUR12_MAX` | 0xfff | established | odsy binary analysis of the shipped GL library texture routines | largest channel value |
| `COLOUR12_ROUND_SCALE` | 0xfff | established | odsy binary analysis of the shipped GL library texture routines | colour-table conversion, trunc(4095 x + 0.5); the environment and border colours use trunc(4096 x) |
| `COLTAB_A_BASE` | 0x3e00 | established | odsy binary analysis of the shipped GL library texture routines | red and green lanes |
| `COLTAB_B_BASE` | 0x3e10 | established | odsy binary analysis of the shipped GL library texture routines | blue and alpha lanes |
| `COLTAB_C_BASE` | 0x3e20 | inferred | odsy binary analysis of the shipped GL library texture routines | never sent |
| `COLTAB_D_BASE` | 0x3e30 | inferred | odsy binary analysis of the shipped GL library texture routines | never sent |
| `COLTAB_ENTRIES` | 0x100 | established | odsy binary analysis of the shipped GL library texture routines | entries in the texture colour table |
| `COLTAB_MAX_WIDTH` | 0x100 | established | odsy binary analysis of the shipped GL library texture routines | widest table an application may load |
| `COLTAB_UPLOAD_LAST` | 0xf | established | odsy binary analysis of the shipped GL library texture routines | last colour-table upload index, 0 to 15 |
| `COLTAB_UPLOAD_SHIFT` | 0x4 | established | odsy binary analysis of the shipped GL library texture routines | upload index is entry >> 4 |
| `COLTAB_UPLOAD_WORDS` | 0x10 | established | odsy binary analysis of the shipped GL library texture routines | words per colour-table upload |
| `COLTAB_WORD_MASK` | 0xf | established | odsy binary analysis of the shipped GL library texture routines | word index within an upload is entry & 15 |
| `DETAIL_COUNT_MAX` | 0xf | established | odsy binary analysis of the shipped GL library texture routines | largest detail level sent in MODE_W0 |
| `DETAIL_FIRST` | 0x31 | established | odsy binary analysis of the shipped GL library texture routines | lowest level-table entry a detail image can use (64 - 15) |
| `ENV_WORDS` | 0x5 | established | odsy binary analysis of the shipped GL library texture routines | operand count of the TEXENV command |
| `FMT_INDEX_MAX_USED` | 0x31 | established | odsy binary analysis of the shipped GL library texture routines | 0..49 span the tables |
| `LEVEL_TABLE_ENTRIES` | 0x40 | established | odsy binary analysis of the shipped GL library texture routines | level descriptors in the table |
| `LOD_BITS` | 0xe | established | odsy binary analysis of the shipped GL library texture routines | width of the LOD value field, bits 13:0 |
| `LOD_LIMIT` | 0xf | established | odsy binary analysis of the shipped GL library texture routines | min/max clamp |
| `LOD_MAX_DEFAULT` | 0xf00 | established | odsy binary analysis of the shipped GL library texture routines | 15.0 |
| `LOD_MIN_DEFAULT` | 0x3100 | established | odsy binary analysis of the shipped GL library texture routines | -15.0 |
| `LOD_WORDS` | 0x4 | established | odsy binary analysis of the shipped GL library texture routines | operand count of the TEXLOD command |
| `MODE_WORDS` | 0x7 | established | odsy binary analysis of the shipped GL library texture routines | operand count of the TEXMODE command |
| `OFFSET_WORDS` | 0x3 | established | odsy binary analysis of the shipped GL library texture routines | operand count of the TEXOFFSET command |
| `OP_DETAIL` | 0x3e40 | established | odsy binary analysis of the shipped GL library texture routines | add the upload number, 0 to 15; 16 operands |
| `OP_FIRSTLEVEL` | 0x406 | established | odsy binary analysis of the shipped GL library texture routines |  |
| `OP_LEVEL` | 0xe80 | established | odsy binary analysis of the shipped GL library texture routines | add the level-table entry, 0 to 63 |
| `OP_SCALE_BIAS` | 0x203b | established | odsy binary analysis of the shipped GL library texture routines | post-filter scale and bias, 8 operands |
| `OP_TARGET` | 0x405 | established | odsy binary analysis of the shipped GL library texture routines |  |
| `OP_TEXENV` | 0x141b | established | odsy binary analysis of the shipped GL library texture routines |  |
| `OP_TEXLOD` | 0x1013 | established | odsy binary analysis of the shipped GL library texture routines |  |
| `OP_TEXMODE` | 0x1c16 | established | odsy binary analysis of the shipped GL library texture routines | same as BUZZ_OP_TEXMODE |
| `OP_TEXOFFSET` | 0xc3e | established | odsy binary analysis of the shipped GL library texture routines |  |
| `PIXCLASS_COUNT` | 0x12 | established | odsy binary analysis of the shipped GL library texture routines | pixel classes 0 to 17; classes 18 and above fail on the move path |
| `PRIMARY_LAST` | 0xf | established | odsy binary analysis of the shipped GL library texture routines | last level-table entry of a primary mipmap chain |
| `PRIMARY_LEVELS_MAX` | 0x10 | established | odsy binary analysis of the shipped GL library texture routines | most primary levels |
| `SCRATCH_LEVEL` | 0x3c | established | odsy binary analysis of the shipped GL library texture routines | entry the on-board mipmap builder and the pixel-to-texture move use |
| `SIZE_MAX` | 0x8000 | established | odsy binary analysis of the shipped GL library texture routines | largest level size less its border, in texels |
| `SLICE_STRIDE_BASE` | 0x20 | established | odsy binary analysis of the shipped GL library texture routines | a 3D slice is (SLICE_STRIDE_BASE << size code) << word 2 address units of 16 bytes |
| `TABLE_LAST` | 0x3f | established | odsy binary analysis of the shipped GL library texture routines | last level-table entry |
| `TILE_TEXELS` | 0x10 | established | odsy binary analysis of the shipped GL library texture routines | side of a tile, in texels |
| `UNUSED_FIRST` | 0x10 | established | odsy binary analysis of the shipped GL library texture routines | first level-table entry activation never writes |
| `UNUSED_LAST` | 0x30 | established | odsy binary analysis of the shipped GL library texture routines | last level-table entry activation never writes |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `COLTAB_A` | 0x123456 | example | red=291, green=1110, kept=0 |
| `COLTAB_B` | 0xabcdef | example | blue=2748, alpha=3567, kept=0 |
| `ENV_W1` | 0xffffff | vector | red=4095, green=4095 |
| `ENV_W2` | 0xffffff | vector | blue=4095, alpha=4095 |
| `LOD` | 0xf00 | vector | value=3840 |
| `LOD` | 0x3100 | vector | value=12544 |
| `MODE_W0` | 0x8000000 | example | detail_modulate=0, detail_level=4, log2_s=0, log2_t=0, log2_r=0 |
| `MODE_W1` | 0xfc0000 | example | max_clamp=0, wrap_aux=63 |
