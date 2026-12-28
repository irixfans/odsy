# The blend frame's residue: measurements and fits

How far the `blend` frame of the VPro (Odyssey, `odsy`, BUZZ) field diagnostics can be
rebuilt, and what is left over. `retools/tools/odsy/odydiags_blend_fit.py` takes apart the
difference between the rebuilt and the stored frame. The stored frame is
the board simulator's output, not a capture from a board, so every result is a
statement about that simulator's stream and frame. The rebuild is
`retools/tools/odsy/odydiags_frame_check.py --test blend` under the rules of
[raster.md](raster.md): 12,598 of 1,310,720 pixels differ.

The nine panels draw two quads each. Panel 0 has blending off; panels 1 to 8 set
block 0x004 bit 17 with blend equation 5, which the diagnostics use to select the
logic operation, so none of them tests the blend arithmetic (**established** for
the streams).

```
uv run --with numpy python retools/tools/odsy/odydiags_blend_fit.py [panels|amplify|dither|fit|frame|iris|all]
```

It needs numpy for `fit`, `frame` and `iris`, and the Internal Support Tools 2.7
diagnostics package under `root/builds/odydiags-6.5.15`
([file list](../../references/irix-files.md)). The 128 x 64 frames also need
`--program 214,224,234` when built with `odydiags_frame_check.py`. `frame`
rebuilds the whole frame six times and takes about two minutes. `all` output from the run behind these numbers is in
[software/ucode/runs/odydiags-blend-fit-candidates.txt](../../software/ucode/runs/odydiags-blend-fit-candidates.txt).

## What each part measures

| Command | Measures |
| --- | --- |
| `panels` | Pixels the rebuild gets wrong in each of the nine panels, and how many of them differ by more than 3 in some byte |
| `amplify` | For the panels that combine source and destination bit by bit, how many of those large errors vanish when the operation is applied to the stored COPY and NOOP panels instead of the rebuild's |
| `dither` | The primitives drawn under each value of block 0x004 and each logic operation, and every begin and end pair drawn with block 0x004 bit 18 set |
| `fit` | Candidate colour arithmetic for panel 0, which draws no logic operation: pixels each candidate leaves different |
| `frame` | A change to the colour packing, applied to the whole frame |
| `iris` | The iris emulator's colour arithmetic on panel 0 and on every frame ([raster-reference.md](raster-reference.md#the-iris-vpro-colour-path)) |

## Short answer: the blend arithmetic and dither

Also searched as: blend arithmetic, multiply-round mode, intermediate width, dither, vendor-frame blend mismatch, isolated large errors in the blend panels.

- **Colour interpolation arithmetic: unknown.** An unblended fragment stores floor(256 c) (**established** for the simulator's frames, **inferred** for the board). Panel 0 is low by one step in red and blue at most of its differing pixels, and no tried multiply-round mode, intermediate width, weight width, 1/w width or published interpolation form reaches zero (table below). The closest is the fitted model of `odydiags_frame_check.py --blend-fit`, which is not a known arithmetic. Would be settled by the board simulator that drew the frames, which no held release ships ([routes tried](#routes-tried)); a 12-bit readback from a board would settle the board, not the simulator.
- **Blend rounding: unknown.** No pixel of this frame is blended. The 12-bit width of the pipeline is published ([raster-reference.md](raster-reference.md#summary)). Would be settled by a blended readback with chosen source and destination values from a board.
- **Dither: unknown, and not exercised.** The enable is bit 18 of block 0x004 (**established**), and it is clear for every drawn primitive of every stored stream, so no frame shows dither either way. No held software loads a dither matrix or computes the pattern. Would be settled by a low-intensity gradient into a narrow window on a board with `GL_DITHER` on and off.
- **The isolated large errors are not coverage or order errors.** Applying each logic operation to the stored copy and no-op panels reproduces 1311 of the 1325 large errors, so they are the panel 0 one-step residue amplified by the bitwise operations (**established**, below).

## Results

**Established** (counts from the run above, for this frame):

- Panel 0 differs in 1070 pixels, 730 red, 727 green, 751 blue and 244 alpha
  bytes, almost all one step low. The stored COPY panel equals panel 0 pixel for
  pixel.
- 1325 pixels differ by more than 3 steps, all in the AND, AND_REVERSE,
  AND_INVERTED, XOR and OR panels (232, 248, 225, 379 and 241). The CLEAR, COPY
  and NOOP panels have none. Applying each operation to the stored COPY and NOOP
  panels' pixels reproduces the stored pixel (or the stored destination, where
  the second quad does not cover) for 1311 of the 1325: all of AND, AND_REVERSE
  and AND_INVERTED, 370 of 379 in XOR, 236 of 241 in OR. A one-step difference at
  a carry boundary changes many bits under these operations, so the large errors
  are the panel 0 residue amplified, not coverage or ordering errors.
- Block 0x004 bit 18 is clear for every drawn primitive; the only pair with it
  set is a begin and end with no vertex. The panels draw ten quads under 0x2200
  and eight under 0x22200 with a logic operation.

**Inferred**, a partial account of the panel 0 residue (pixels left different of
13,934):

| Candidate | Pixels | Grade |
| --- | --- | --- |
| baseline, floor(256 c) | 1070 | inferred |
| floor(256 c + b), b from 0.01 to 0.15 | 1053 (b = 0.03) to 3514 | inferred |
| 12-bit vertex colours, the weighted sum quantised, then to 8 bits: best | 774 (sum rounded up, then >> 4) | inferred |
| weights held to 10 to 16 bits in the forms tried, plus 0, 0.5 or 1 low bit | 735 best of 1368 variants | inferred |
| vertex 1/w with a 6 to 14 bit mantissa, three rounding modes, plus one low bit | 729 best | inferred |
| iris VPro colour path (f32 weights, 12.12 colour, floor store; [raster-reference.md](raster-reference.md)) | 1073 | inferred |
| red, green and blue plus one 12-bit low bit (1/16 of an output step), alpha unchanged, 1.0 as 4096 | 556 | inferred |
| the same with the vertex colour 1.0 as 4095 | 782 | inferred |
| the same with red, green and blue 1.0 as 4095 at the vertices and alpha 1.0 as 4096 | 500 | inferred |

With the same change applied to every panel's packing (`frame`), the whole frame
differs in 10,051 pixels, 900 of them over 3 steps (baseline 12,598 and 1325).
Converting the interpolated colour as round(4095 c) + 1 instead gives 10,044 and
970 (panel 0: 571).

`odydiags_frame_check.py --test blend --blend-fit` does better than any row above:
332 pixels of panel 0, 5015 of the whole frame (502 of them over 3 steps) and 31
of the 128 x 64 frame. It holds a value as a signed offset from 0.5 in sixteenths
of a step, truncated toward zero, and moves 0.06/256 of weight from the third
vertex of each triangle to the other vertex that is not the first
([raster.md](raster.md#fitted-without-a-match); **inferred**, a fit with no known
arithmetic behind it).

One constant fits one triangle: in the 5981-pixel triangle of the second quad
whose vertex colours are 0, 0.5 and 0.5, adding 1/16 of a step to red, green and
blue leaves 3 pixels different per channel against 370, and any constant from
0.062 to 0.0635 leaves 3 to 5. Nothing fits the rest: the other triangle of that
quad keeps 114 to 134 pixels per channel with the constant, and the first quad's
green 33 to 86. The offsets the stored bytes allow (the last table of `fit`)
change sign with the value, which no constant, weight width, 12-bit conversion
or 1/w width tried explains. The form of the simulator's colour interpolation is
**unknown**.

## Routes tried

- Fits of the stored bytes: the table above, the `--blend-fit` model, and the
  plane and edge-distance forms of US 6,259,460 in f32 and f64, which leave
  1069 and 1070 pixels ([raster-reference.md](raster-reference.md#replay-results)).
- The simulator's own constants: not available (**established** for what is
  held). `odydiags` replays recorded register writes and compares CRCs; its
  `.text` has only a few dozen floating-point arithmetic instructions, so it
  holds no rasteriser, and the Internal Support Tools package ships only that
  program, its frames, its microcode and a wrapper script. The IRIX 6.5.7
  Odyssey driver source has a simulation build that passes register accesses to
  a simulator whose code is not in the 6.5.5 or 6.5.7 source trees.

## Cold read

Last read at ffccaa18c375 on 2026-12-28: 5 gaps fixed, 3 hardware-only, 3 model approximations listed below.

Read against the QEMU `sgi-origami` model at b9ee65669ee1 and its drawing engine (iris fork 2ae6ead2513c).
Hardware-only: the board's colour interpolation arithmetic, its blend rounding and its dither pattern. The
simulator's own interpolation arithmetic also stays open, since its code is not held.

- Colour interpolation: the engine uses f32 barycentrics, 15-bit weights and 12.12 colour, which leaves 1073 pixels of panel 0 different from the simulator's frame.
- Blend: the engine rounds each 12-bit product to 12 bits; no stored frame tests it.
- Dither: the engine draws undithered and logs the first request.
