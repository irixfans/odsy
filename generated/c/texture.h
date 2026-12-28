/* generated from devices/texture/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 f34d34038a7de3d135a664dacc97e3ef76bb2ad97c051984f9960bbe9bb60049 */
/* VPro (Odyssey) "Buzz" texture state: environment, */
#ifndef TEX_GEN_H
#define TEX_GEN_H

#include <stdint.h>


/*
 * Texture class (the "Class" column of the [format
 * table](texture-formats.md#the-table)): the component set the
 * environment sees, a 3-bit value stored in sampler word bits 25:23
 * ([`SAMPLER.activation`](../buzz/registers.md#word-sampler-samplerword)). The
 * library
 * returns it from the index and the OpenGL internal format the
 * application named, so the class cannot be derived from the index alone.
 * Established as the values returned; the names are inferred from the
 * formats that give each. The board's use of the field is unknown; a board draw
 * with fixed texel data and each class in turn would settle it.
 */
/* word CLASS: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_CLASS_WIDTH                              32 /* established */
#define TEX_CLASS_VALUE_SHIFT                        0 /* established */
#define TEX_CLASS_VALUE_MASK                         0x7u
#define TEX_CLASS_VALUE_INPLACE (TEX_CLASS_VALUE_MASK << TEX_CLASS_VALUE_SHIFT)
#define TEX_CLASS_VALUE_NONE                         0 /* established */
#define TEX_CLASS_VALUE_ALPHA                        1 /* inferred */
#define TEX_CLASS_VALUE_LUMINANCE                    2 /* inferred */
#define TEX_CLASS_VALUE_LUMINANCE_ALPHA              3 /* inferred */
#define TEX_CLASS_VALUE_INTENSITY                    4 /* inferred */
#define TEX_CLASS_VALUE_RGB                          5 /* inferred */
#define TEX_CLASS_VALUE_RGBA                         6 /* inferred */

/*
 * One colour-table entry's red (bits 23:12) and green (bits 11:0), 12-bit
 * values. Upload `COLTAB_A_BASE` + i holds entries 16 i to 16 i + 15 in order.
 * Bits
 * 31:24 are kept from the library's record. See [the colour
 * table](texture-state.md#texture-colour-table-and-the-0x3e00-and-0x3e10-uploads).
 */
/* word COLTAB_A: 32 bits; odsy binary analysis of the shipped GL library
 * texture routines */
#define TEX_COLTAB_A_WIDTH                           32 /* unknown */
#define TEX_COLTAB_A_KEPT_SHIFT                      24 /* unknown */
#define TEX_COLTAB_A_KEPT_MASK                       0xffu
#define TEX_COLTAB_A_KEPT_INPLACE (TEX_COLTAB_A_KEPT_MASK << TEX_COLTAB_A_KEPT_SHIFT)
#define TEX_COLTAB_A_RED_SHIFT                       12 /* established */
#define TEX_COLTAB_A_RED_MASK                        0xfffu
#define TEX_COLTAB_A_RED_INPLACE (TEX_COLTAB_A_RED_MASK << TEX_COLTAB_A_RED_SHIFT)
#define TEX_COLTAB_A_GREEN_SHIFT                     0 /* established */
#define TEX_COLTAB_A_GREEN_MASK                      0xfffu
#define TEX_COLTAB_A_GREEN_INPLACE (TEX_COLTAB_A_GREEN_MASK << TEX_COLTAB_A_GREEN_SHIFT)

/*
 * One colour-table entry's blue (bits 23:12) and alpha (bits 11:0), 12-bit
 * values. Upload `COLTAB_B_BASE` + i holds entries 16 i to 16 i + 15 in order.
 * Bits
 * 31:24 are kept from the library's record. See [the colour
 * table](texture-state.md#texture-colour-table-and-the-0x3e00-and-0x3e10-uploads).
 */
/* word COLTAB_B: 32 bits; odsy binary analysis of the shipped GL library
 * texture routines */
#define TEX_COLTAB_B_WIDTH                           32 /* unknown */
#define TEX_COLTAB_B_KEPT_SHIFT                      24 /* unknown */
#define TEX_COLTAB_B_KEPT_MASK                       0xffu
#define TEX_COLTAB_B_KEPT_INPLACE (TEX_COLTAB_B_KEPT_MASK << TEX_COLTAB_B_KEPT_SHIFT)
#define TEX_COLTAB_B_BLUE_SHIFT                      12 /* established */
#define TEX_COLTAB_B_BLUE_MASK                       0xfffu
#define TEX_COLTAB_B_BLUE_INPLACE (TEX_COLTAB_B_BLUE_MASK << TEX_COLTAB_B_BLUE_SHIFT)
#define TEX_COLTAB_B_ALPHA_SHIFT                     0 /* established */
#define TEX_COLTAB_B_ALPHA_MASK                      0xfffu
#define TEX_COLTAB_B_ALPHA_INPLACE (TEX_COLTAB_B_ALPHA_MASK << TEX_COLTAB_B_ALPHA_SHIFT)

/*
 * Environment mode. Values 0, 6 and 7 are never sent. The setter changes
 * bits 2:0 only; driver initialisation sets them to 2 (modulate).
 * `GL_PHASE_SGIX` is not an environment mode: it is a filter, and sets bit 17
 * of the sampler word.
 */
/* word ENV_W0: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_ENV_W0_WIDTH                             32 /* unknown */
#define TEX_ENV_W0_UNWRITTEN_SHIFT                   3 /* unknown */
#define TEX_ENV_W0_UNWRITTEN_MASK                    0x1fffffffu
#define TEX_ENV_W0_UNWRITTEN_INPLACE (TEX_ENV_W0_UNWRITTEN_MASK << TEX_ENV_W0_UNWRITTEN_SHIFT)
#define TEX_ENV_W0_MODE_SHIFT                        0 /* established */
#define TEX_ENV_W0_MODE_MASK                         0x7u
#define TEX_ENV_W0_MODE_INPLACE (TEX_ENV_W0_MODE_MASK << TEX_ENV_W0_MODE_SHIFT)
#define TEX_ENV_W0_MODE_REPLACE                      1 /* established */
#define TEX_ENV_W0_MODE_MODULATE                     2 /* established */
#define TEX_ENV_W0_MODE_DECAL                        3 /* established */
#define TEX_ENV_W0_MODE_BLEND                        4 /* established */
#define TEX_ENV_W0_MODE_ADD                          5 /* established */

/*
 * Words 1 and 2 are the environment colour, four unsigned 12-bit channels: red
 * (word 1 bits 23:12), green (word 1 bits 11:0), blue (word 2 bits 23:12) and
 * alpha (word 2 bits 11:0). Each float is clamped to [0, 1], then converts to 0
 * for x <= 0 and otherwise to trunc(x * 4096) clamped to 4095. Bits 31:24 of
 * both words are never written by the colour stores. Mode add overwrites all
 * four
 * channels with 4095, so both words carry 0xffffff. Established as what the
 * library sends.
 */
/* word ENV_W1: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_ENV_W1_WIDTH                             32 /* unknown */
#define TEX_ENV_W1_TOP_SHIFT                         24 /* unknown */
#define TEX_ENV_W1_TOP_MASK                          0xffu
#define TEX_ENV_W1_TOP_INPLACE (TEX_ENV_W1_TOP_MASK << TEX_ENV_W1_TOP_SHIFT)
#define TEX_ENV_W1_RED_SHIFT                         12 /* established */
#define TEX_ENV_W1_RED_MASK                          0xfffu
#define TEX_ENV_W1_RED_INPLACE (TEX_ENV_W1_RED_MASK << TEX_ENV_W1_RED_SHIFT)
#define TEX_ENV_W1_GREEN_SHIFT                       0 /* established */
#define TEX_ENV_W1_GREEN_MASK                        0xfffu
#define TEX_ENV_W1_GREEN_INPLACE (TEX_ENV_W1_GREEN_MASK << TEX_ENV_W1_GREEN_SHIFT)

/* word ENV_W2: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_ENV_W2_WIDTH                             32 /* unknown */
#define TEX_ENV_W2_TOP_SHIFT                         24 /* unknown */
#define TEX_ENV_W2_TOP_MASK                          0xffu
#define TEX_ENV_W2_TOP_INPLACE (TEX_ENV_W2_TOP_MASK << TEX_ENV_W2_TOP_SHIFT)
#define TEX_ENV_W2_BLUE_SHIFT                        12 /* established */
#define TEX_ENV_W2_BLUE_MASK                         0xfffu
#define TEX_ENV_W2_BLUE_INPLACE (TEX_ENV_W2_BLUE_MASK << TEX_ENV_W2_BLUE_SHIFT)
#define TEX_ENV_W2_ALPHA_SHIFT                       0 /* established */
#define TEX_ENV_W2_ALPHA_MASK                        0xfffu
#define TEX_ENV_W2_ALPHA_INPLACE (TEX_ENV_W2_ALPHA_MASK << TEX_ENV_W2_ALPHA_SHIFT)

/*
 * Words 3 and 4 are always zero for OpenGL texturing: the initialiser
 * stores zero in both and no texture setter writes either. established as
 * what is sent. Their meaning is unknown. The image-transfer steps save
 * and restore the whole block as a copy, so they cannot change it.
 */
/* word ENV_W3: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_ENV_W3_WIDTH                             32 /* unknown */
#define TEX_ENV_W3_BITS_SHIFT                        0 /* unknown */
#define TEX_ENV_W3_BITS_MASK                         0xffffffffu
#define TEX_ENV_W3_BITS_INPLACE (TEX_ENV_W3_BITS_MASK << TEX_ENV_W3_BITS_SHIFT)

/* word ENV_W4: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_ENV_W4_WIDTH                             32 /* unknown */
#define TEX_ENV_W4_BITS_SHIFT                        0 /* unknown */
#define TEX_ENV_W4_BITS_MASK                         0xffffffffu
#define TEX_ENV_W4_BITS_INPLACE (TEX_ENV_W4_BITS_MASK << TEX_ENV_W4_BITS_SHIFT)

/*
 * First level descriptor index (block 0x006, one operand): bits 5:0 name the
 * level descriptor the texture unit reads as level 0. Activation writes 0; the
 * on-board mipmap builder writes 60 (`SCRATCH_LEVEL`) and restores the saved
 * word. Bits 31:6 have no writer and stay 0. Established as what the library
 * sends.
 */
/* word FIRSTLEVEL: 32 bits; odsy binary analysis of the shipped GL library
 * texture routines */
#define TEX_FIRSTLEVEL_WIDTH                         32 /* unknown */
#define TEX_FIRSTLEVEL_UNWRITTEN_SHIFT               6 /* unknown */
#define TEX_FIRSTLEVEL_UNWRITTEN_MASK                0x3ffffffu
#define TEX_FIRSTLEVEL_UNWRITTEN_INPLACE (TEX_FIRSTLEVEL_UNWRITTEN_MASK << TEX_FIRSTLEVEL_UNWRITTEN_SHIFT)
#define TEX_FIRSTLEVEL_INDEX_SHIFT                   0 /* established */
#define TEX_FIRSTLEVEL_INDEX_MASK                    0x3fu
#define TEX_FIRSTLEVEL_INDEX_INPLACE (TEX_FIRSTLEVEL_INDEX_MASK << TEX_FIRSTLEVEL_INDEX_SHIFT)

/* word FMT: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_FMT_WIDTH                                32 /* established */
#define TEX_FMT_INDEX_SHIFT                          0 /* established */
#define TEX_FMT_INDEX_MASK                           0x3fu
#define TEX_FMT_INDEX_INPLACE (TEX_FMT_INDEX_MASK << TEX_FMT_INDEX_SHIFT)
#define TEX_FMT_INDEX_A8                             0 /* established */
#define TEX_FMT_INDEX_A8_ALT                         1 /* established */
#define TEX_FMT_INDEX_I8                             2 /* established */
#define TEX_FMT_INDEX_I8_ALT                         3 /* established */
#define TEX_FMT_INDEX_L8                             4 /* established */
#define TEX_FMT_INDEX_L8_ALT                         5 /* established */
#define TEX_FMT_INDEX_R3G3B2                         6 /* established */
#define TEX_FMT_INDEX_R3G3B2_ALT                     7 /* established */
#define TEX_FMT_INDEX_A12                            8 /* established */
#define TEX_FMT_INDEX_I12                            9 /* established */
#define TEX_FMT_INDEX_L12                            10 /* established */
#define TEX_FMT_INDEX_L8A8                           11 /* established */
#define TEX_FMT_INDEX_RGBA4                          12 /* established */
#define TEX_FMT_INDEX_RGB5A1                         13 /* established */
#define TEX_FMT_INDEX_L12A12                         16 /* established */
#define TEX_FMT_INDEX_RGBA8                          17 /* established */
#define TEX_FMT_INDEX_RGB10A2                        18 /* established */
#define TEX_FMT_INDEX_RGBA12_MOVE                    32 /* inferred */
#define TEX_FMT_INDEX_RGBA12                         33 /* established */
#define TEX_FMT_INDEX_ICC_RGB                        48 /* established */
#define TEX_FMT_INDEX_ICC_RGBA                       49 /* established */

/*
 * Level descriptor word 2
 * ([`TEXTURE_LEVEL_DESCRIPTOR_2`](../buzz/registers.md#word-texture_level_descriptor_2-texlevelw2)),
 * written for 3D targets as the base-2 ceiling of the slice tile count (0 for a
 * count below 2) and 0 otherwise. That the board takes its slice spacing from
 * it
 * is inferred, as the only reading under which a later sample finds what an
 * upload wrote.
 *
 * The library fills one level-table entry for a 3D target and does not change
 * the filter, so a mipmap filter code can reach the board with a single level
 * descriptor. The porting guide and a published patent say 3D mipmapping is not
 * implemented, so the board is inferred to read level 0 nearest or linear.
 */
/* word LEVEL3D_W2: 32 bits; odsy binary analysis of the shipped GL library
 * texture routines */
#define TEX_LEVEL3D_W2_WIDTH                         32 /* established */
#define TEX_LEVEL3D_W2_SLICE_EXP_SHIFT               0 /* established */
#define TEX_LEVEL3D_W2_SLICE_EXP_MASK                0xfffu
#define TEX_LEVEL3D_W2_SLICE_EXP_INPLACE (TEX_LEVEL3D_W2_SLICE_EXP_MASK << TEX_LEVEL3D_W2_SLICE_EXP_SHIFT)

/*
 * One of the four operands of `OP_TEXLOD`: two's complement with eight fraction
 * bits in bits 13:0, trunc(x * 256) & 0x3fff. The biases are clamped to
 * [-32, 31.996] and the limits to [-15, 15] (`LOD_LIMIT`); the maximum sent is
 * min(MAX_LOD, MAX_LEVEL - BASE_LEVEL). The defaults are 0x3100 (-15.0) for the
 * minimum and 0x0f00 (15.0) for the maximum. `GL_TEXTURE_LOD_BIAS_R_SGIX` never
 * reaches the board. Established as what the library sends
 * ([BUZZ notes](../buzz/README.md)).
 */
/* word LOD: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_LOD_WIDTH                                32 /* established */
#define TEX_LOD_VALUE_SHIFT                          0 /* established */
#define TEX_LOD_VALUE_MASK                           0x3fffu
#define TEX_LOD_VALUE_INPLACE (TEX_LOD_VALUE_MASK << TEX_LOD_VALUE_SHIFT)

/*
 * Operand 0 of `OP_TEXMODE`.
 *
 * Bits 14:10, 9:5 and 4:0 are the log2 of the base level's size on S, T and R,
 * border excluded: the level 0 size exponent less the base level, at least 0.
 *
 * Bits 24:20 and 19:15 hold the log2 width and height of the detail texture's
 * level 0, border excluded, with no base-level subtraction. The library writes
 * them only for a detail magnification filter on a 2D target when the detail's
 * level-0 format index equals the primary's and its first level is not empty;
 * otherwise it sets the filter field to 1 (linear) and leaves them stale, so
 * they matter only while the sampler word carries magnification code 2, 3 or 4.
 * Established as library writes; that the board reads the detail size from them
 * is inferred.
 *
 * detail_level (bits 29:25) is the detail level as a positive count,
 * min(-level, 15). detail_modulate (bit 31) is 1 for the modulate detail
 * function and 0 for add. Detail entries sit at the top of the level table
 * ([detail size and entries](texture-state.md#detail-size-and-entries)). A new
 * texture object holds 0x08000000, so the field reads level 4 until the
 * application sets one, and bit 30 starts clear; no routine read writes bit 30.
 */
/* word MODE_W0: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_MODE_W0_WIDTH                            32 /* unknown */
#define TEX_MODE_W0_DETAIL_MODULATE_SHIFT            31 /* established */
#define TEX_MODE_W0_DETAIL_MODULATE_MASK             0x1u
#define TEX_MODE_W0_DETAIL_MODULATE_INPLACE (TEX_MODE_W0_DETAIL_MODULATE_MASK << TEX_MODE_W0_DETAIL_MODULATE_SHIFT)
#define TEX_MODE_W0_BIT30_SHIFT                      30 /* unknown */
#define TEX_MODE_W0_BIT30_MASK                       0x1u
#define TEX_MODE_W0_BIT30_INPLACE (TEX_MODE_W0_BIT30_MASK << TEX_MODE_W0_BIT30_SHIFT)
#define TEX_MODE_W0_DETAIL_LEVEL_SHIFT               25 /* established */
#define TEX_MODE_W0_DETAIL_LEVEL_MASK                0x1fu
#define TEX_MODE_W0_DETAIL_LEVEL_INPLACE (TEX_MODE_W0_DETAIL_LEVEL_MASK << TEX_MODE_W0_DETAIL_LEVEL_SHIFT)
#define TEX_MODE_W0_DETAIL_LOG2_W_SHIFT              20 /* inferred */
#define TEX_MODE_W0_DETAIL_LOG2_W_MASK               0x1fu
#define TEX_MODE_W0_DETAIL_LOG2_W_INPLACE (TEX_MODE_W0_DETAIL_LOG2_W_MASK << TEX_MODE_W0_DETAIL_LOG2_W_SHIFT)
#define TEX_MODE_W0_DETAIL_LOG2_H_SHIFT              15 /* inferred */
#define TEX_MODE_W0_DETAIL_LOG2_H_MASK               0x1fu
#define TEX_MODE_W0_DETAIL_LOG2_H_INPLACE (TEX_MODE_W0_DETAIL_LOG2_H_MASK << TEX_MODE_W0_DETAIL_LOG2_H_SHIFT)
#define TEX_MODE_W0_LOG2_S_SHIFT                     10 /* inferred */
#define TEX_MODE_W0_LOG2_S_MASK                      0x1fu
#define TEX_MODE_W0_LOG2_S_INPLACE (TEX_MODE_W0_LOG2_S_MASK << TEX_MODE_W0_LOG2_S_SHIFT)
#define TEX_MODE_W0_LOG2_T_SHIFT                     5 /* inferred */
#define TEX_MODE_W0_LOG2_T_MASK                      0x1fu
#define TEX_MODE_W0_LOG2_T_INPLACE (TEX_MODE_W0_LOG2_T_MASK << TEX_MODE_W0_LOG2_T_SHIFT)
#define TEX_MODE_W0_LOG2_R_SHIFT                     0 /* inferred */
#define TEX_MODE_W0_LOG2_R_MASK                      0x1fu
#define TEX_MODE_W0_LOG2_R_INPLACE (TEX_MODE_W0_LOG2_R_MASK << TEX_MODE_W0_LOG2_R_SHIFT)

/*
 * Operands 1, 2 and 3 of `OP_TEXMODE` are `MODE_W1` (S), `MODE_W2` (T) and
 * `MODE_W3` (R), with the same layout.
 *
 * max_clamp (bits 16:0) is in whole texels: trunc(2^n * clamp), where n is the
 * level size exponent less the base level (at least 0) and clamp the per-axis
 * maximum-clamp parameter (default 1.0), so the default is the whole level
 * size.
 * The conversion truncates and the 17-bit mask wraps. The
 * `GL_SGIX_texture_coordinate_clamp` specification defines the parameter as the
 * upper bound under `GL_CLAMP`; what the board does with it under other wraps
 * is unknown. wrap_aux (bits 23:18) is set with that axis's wrap mode (see
 * `WRAPAUX`); its meaning on the board is unknown. Bit 17 and bits 31:24 are
 * kept from the previous word and never named by a store.
 */
/* word MODE_W1: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_MODE_W1_WIDTH                            32 /* unknown */
#define TEX_MODE_W1_TOP_SHIFT                        24 /* unknown */
#define TEX_MODE_W1_TOP_MASK                         0xffu
#define TEX_MODE_W1_TOP_INPLACE (TEX_MODE_W1_TOP_MASK << TEX_MODE_W1_TOP_SHIFT)
#define TEX_MODE_W1_WRAP_AUX_SHIFT                   18 /* established */
#define TEX_MODE_W1_WRAP_AUX_MASK                    0x3fu
#define TEX_MODE_W1_WRAP_AUX_INPLACE (TEX_MODE_W1_WRAP_AUX_MASK << TEX_MODE_W1_WRAP_AUX_SHIFT)
#define TEX_MODE_W1_BIT17_SHIFT                      17 /* unknown */
#define TEX_MODE_W1_BIT17_MASK                       0x1u
#define TEX_MODE_W1_BIT17_INPLACE (TEX_MODE_W1_BIT17_MASK << TEX_MODE_W1_BIT17_SHIFT)
#define TEX_MODE_W1_MAX_CLAMP_SHIFT                  0 /* established */
#define TEX_MODE_W1_MAX_CLAMP_MASK                   0x1ffffu
#define TEX_MODE_W1_MAX_CLAMP_INPLACE (TEX_MODE_W1_MAX_CLAMP_MASK << TEX_MODE_W1_MAX_CLAMP_SHIFT)

/* word MODE_W2: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_MODE_W2_WIDTH                            32 /* unknown */
#define TEX_MODE_W2_TOP_SHIFT                        24 /* unknown */
#define TEX_MODE_W2_TOP_MASK                         0xffu
#define TEX_MODE_W2_TOP_INPLACE (TEX_MODE_W2_TOP_MASK << TEX_MODE_W2_TOP_SHIFT)
#define TEX_MODE_W2_WRAP_AUX_SHIFT                   18 /* established */
#define TEX_MODE_W2_WRAP_AUX_MASK                    0x3fu
#define TEX_MODE_W2_WRAP_AUX_INPLACE (TEX_MODE_W2_WRAP_AUX_MASK << TEX_MODE_W2_WRAP_AUX_SHIFT)
#define TEX_MODE_W2_BIT17_SHIFT                      17 /* unknown */
#define TEX_MODE_W2_BIT17_MASK                       0x1u
#define TEX_MODE_W2_BIT17_INPLACE (TEX_MODE_W2_BIT17_MASK << TEX_MODE_W2_BIT17_SHIFT)
#define TEX_MODE_W2_MAX_CLAMP_SHIFT                  0 /* established */
#define TEX_MODE_W2_MAX_CLAMP_MASK                   0x1ffffu
#define TEX_MODE_W2_MAX_CLAMP_INPLACE (TEX_MODE_W2_MAX_CLAMP_MASK << TEX_MODE_W2_MAX_CLAMP_SHIFT)

/* word MODE_W3: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_MODE_W3_WIDTH                            32 /* unknown */
#define TEX_MODE_W3_TOP_SHIFT                        24 /* unknown */
#define TEX_MODE_W3_TOP_MASK                         0xffu
#define TEX_MODE_W3_TOP_INPLACE (TEX_MODE_W3_TOP_MASK << TEX_MODE_W3_TOP_SHIFT)
#define TEX_MODE_W3_WRAP_AUX_SHIFT                   18 /* established */
#define TEX_MODE_W3_WRAP_AUX_MASK                    0x3fu
#define TEX_MODE_W3_WRAP_AUX_INPLACE (TEX_MODE_W3_WRAP_AUX_MASK << TEX_MODE_W3_WRAP_AUX_SHIFT)
#define TEX_MODE_W3_BIT17_SHIFT                      17 /* unknown */
#define TEX_MODE_W3_BIT17_MASK                       0x1u
#define TEX_MODE_W3_BIT17_INPLACE (TEX_MODE_W3_BIT17_MASK << TEX_MODE_W3_BIT17_SHIFT)
#define TEX_MODE_W3_MAX_CLAMP_SHIFT                  0 /* established */
#define TEX_MODE_W3_MAX_CLAMP_MASK                   0x1ffffu
#define TEX_MODE_W3_MAX_CLAMP_INPLACE (TEX_MODE_W3_MAX_CLAMP_MASK << TEX_MODE_W3_MAX_CLAMP_SHIFT)

/*
 * Operands 5 and 6 of `OP_TEXMODE` (`MODE_W5`, `MODE_W6`) are the border
 * colour,
 * four unsigned 12-bit channels: red and green in operand 5, blue and alpha in
 * operand 6, converted as the environment colour is (`ENV_W1`). A new texture
 * object holds 0 in both words, so the default is (0,0,0,0), which matches the
 * porting guide (007-4271-001 p. 18). Operand 6 bit 24 (`has_offset`) is set
 * for
 * a texture whose level 0 has a border, the complement of sampler word bit 28.
 * Operand 5 bits 31:24 and operand 6 bits 31:25 are unknown.
 */
/* word MODE_W5: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_MODE_W5_WIDTH                            32 /* unknown */
#define TEX_MODE_W5_TOP_SHIFT                        24 /* unknown */
#define TEX_MODE_W5_TOP_MASK                         0xffu
#define TEX_MODE_W5_TOP_INPLACE (TEX_MODE_W5_TOP_MASK << TEX_MODE_W5_TOP_SHIFT)
#define TEX_MODE_W5_RED_SHIFT                        12 /* established */
#define TEX_MODE_W5_RED_MASK                         0xfffu
#define TEX_MODE_W5_RED_INPLACE (TEX_MODE_W5_RED_MASK << TEX_MODE_W5_RED_SHIFT)
#define TEX_MODE_W5_GREEN_SHIFT                      0 /* established */
#define TEX_MODE_W5_GREEN_MASK                       0xfffu
#define TEX_MODE_W5_GREEN_INPLACE (TEX_MODE_W5_GREEN_MASK << TEX_MODE_W5_GREEN_SHIFT)

/* word MODE_W6: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_MODE_W6_WIDTH                            32 /* unknown */
#define TEX_MODE_W6_TOP_SHIFT                        25 /* unknown */
#define TEX_MODE_W6_TOP_MASK                         0x7fu
#define TEX_MODE_W6_TOP_INPLACE (TEX_MODE_W6_TOP_MASK << TEX_MODE_W6_TOP_SHIFT)
#define TEX_MODE_W6_HAS_OFFSET_SHIFT                 24 /* established */
#define TEX_MODE_W6_HAS_OFFSET_MASK                  0x1u
#define TEX_MODE_W6_HAS_OFFSET_INPLACE (TEX_MODE_W6_HAS_OFFSET_MASK << TEX_MODE_W6_HAS_OFFSET_SHIFT)
#define TEX_MODE_W6_BLUE_SHIFT                       12 /* established */
#define TEX_MODE_W6_BLUE_MASK                        0xfffu
#define TEX_MODE_W6_BLUE_INPLACE (TEX_MODE_W6_BLUE_MASK << TEX_MODE_W6_BLUE_SHIFT)
#define TEX_MODE_W6_ALPHA_SHIFT                      0 /* established */
#define TEX_MODE_W6_ALPHA_MASK                       0xfffu
#define TEX_MODE_W6_ALPHA_INPLACE (TEX_MODE_W6_ALPHA_MASK << TEX_MODE_W6_ALPHA_SHIFT)

/*
 * Offset code, level descriptor word 1 bits 28:26. The mipmap builder stores 0
 * (its test for 2 never holds) and the pixel-to-texture move stores 0, or 2 for
 * one source pair that no traced caller supplies, so code 2 is inferred
 * unreachable in shipped software. Whether the board treats 1 to 7 differently
 * from 0 is unknown; drawing one texture with each code on a board would settle
 * it ([the offset
 * code](texture-formats.md#the-offset-code-level-word-1-bits-2826-and-the-offset-flag-pair)).
 */
/* word OFFCODE: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_OFFCODE_WIDTH                            32 /* established */
#define TEX_OFFCODE_VALUE_SHIFT                      0 /* established */
#define TEX_OFFCODE_VALUE_MASK                       0x7u
#define TEX_OFFCODE_VALUE_INPLACE (TEX_OFFCODE_VALUE_MASK << TEX_OFFCODE_VALUE_SHIFT)
#define TEX_OFFCODE_VALUE_NONE                       0 /* established */
#define TEX_OFFCODE_VALUE_CODE2                      2 /* established */

/*
 * Size code c (level descriptor word 1 bits 31:30, generated/c/buzz.h
 * TEXTURE_LEVEL_DESCRIPTOR_1.size_code): 0 for indices 0..15 and 48, 1 for 16,
 * 17, 18
 * and 49, 2 for 32 and 33. The allocator books 2 << c bytes per texel;
 * the texture path and the pixel-to-texture move both send the same
 * quantity (log2 bytes per texel minus 1), inferred for the move's
 * every source object. Code 3 is never sent: the kernel's table accepts
 * element sizes of 16 and 32 bytes (codes 3 and 4) but no format row uses
 * them. Whether the board reads the field as a size, a
 * layout selector or ignores it is unknown. The booked bytes are an
 * upper bound for 2D textures (ICC levels book the full width while the
 * pitch halves it) and a contract for 3D slices (texture-formats.md, "Does
 * anything on the
 * board side depend on the booked bytes per texel?").
 */
/* word SIZE: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_SIZE_WIDTH                               32 /* established */
#define TEX_SIZE_CODE_SHIFT                          0 /* established */
#define TEX_SIZE_CODE_MASK                           0x3u
#define TEX_SIZE_CODE_INPLACE (TEX_SIZE_CODE_MASK << TEX_SIZE_CODE_SHIFT)
#define TEX_SIZE_CODE_B2                             0 /* established */
#define TEX_SIZE_CODE_B4                             1 /* established */
#define TEX_SIZE_CODE_B8                             2 /* established */

/*
 * Active texture target (block 0x005, one operand). The word is shared with the
 * clip-plane and path-selection bits of the same block; only the target bits
 * are
 * listed. The library sets bit 5 for a complete 3D texture, else bit 4 for a
 * complete 2D texture, else bit 3 for a complete 1D texture, and bit 10 with
 * any
 * of them; with no complete texture on an enabled target it clears bits 5:3 and
 * 11:10. Bit 11 is only ever cleared, so its meaning is unknown.
 */
/* word TARGET: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_TARGET_WIDTH                             32 /* unknown */
#define TEX_TARGET_BIT11_SHIFT                       11 /* unknown */
#define TEX_TARGET_BIT11_MASK                        0x1u
#define TEX_TARGET_BIT11_INPLACE (TEX_TARGET_BIT11_MASK << TEX_TARGET_BIT11_SHIFT)
#define TEX_TARGET_ACTIVE_SHIFT                      10 /* established */
#define TEX_TARGET_ACTIVE_MASK                       0x1u
#define TEX_TARGET_ACTIVE_INPLACE (TEX_TARGET_ACTIVE_MASK << TEX_TARGET_ACTIVE_SHIFT)
#define TEX_TARGET_DIM3_SHIFT                        5 /* established */
#define TEX_TARGET_DIM3_MASK                         0x1u
#define TEX_TARGET_DIM3_INPLACE (TEX_TARGET_DIM3_MASK << TEX_TARGET_DIM3_SHIFT)
#define TEX_TARGET_DIM2_SHIFT                        4 /* established */
#define TEX_TARGET_DIM2_MASK                         0x1u
#define TEX_TARGET_DIM2_INPLACE (TEX_TARGET_DIM2_MASK << TEX_TARGET_DIM2_SHIFT)
#define TEX_TARGET_DIM1_SHIFT                        3 /* established */
#define TEX_TARGET_DIM1_MASK                         0x1u
#define TEX_TARGET_DIM1_INPLACE (TEX_TARGET_DIM1_MASK << TEX_TARGET_DIM1_SHIFT)

/*
 * The value that goes into bits 23:18 of an axis's `MODE_W1` to `MODE_W3` word
 * with each wrap code of the sampler word (0 repeat, 1 clamp to edge, 2 clamp,
 * 3 clamp to border). Each axis is set on its own; the R setter sends repeat
 * for
 * any target but 3D.
 */
/* word WRAPAUX: 32 bits; odsy binary analysis of the shipped GL library texture
 * routines */
#define TEX_WRAPAUX_WIDTH                            32 /* established */
#define TEX_WRAPAUX_VALUE_SHIFT                      0 /* established */
#define TEX_WRAPAUX_VALUE_MASK                       0x3fu
#define TEX_WRAPAUX_VALUE_INPLACE (TEX_WRAPAUX_VALUE_MASK << TEX_WRAPAUX_VALUE_SHIFT)
#define TEX_WRAPAUX_VALUE_REPEAT_CLAMP               0 /* established */
#define TEX_WRAPAUX_VALUE_EDGE                       1 /* established */
#define TEX_WRAPAUX_VALUE_BORDER                     63 /* established */

#define TEX_BORDER_MAX                               0x1u /* established */
#define TEX_COLOUR12_BITS                            0xcu /* established */
#define TEX_COLOUR12_LANE_MASK                       0xfffu /* established */
#define TEX_COLOUR12_MAX                             0xfffu /* established */
#define TEX_COLOUR12_ROUND_SCALE                     0xfffu /* established */
#define TEX_COLTAB_A_BASE                            0x3e00u /* established */
#define TEX_COLTAB_B_BASE                            0x3e10u /* established */
#define TEX_COLTAB_C_BASE                            0x3e20u /* inferred */
#define TEX_COLTAB_D_BASE                            0x3e30u /* inferred */
#define TEX_COLTAB_ENTRIES                           0x100u /* established */
#define TEX_COLTAB_MAX_WIDTH                         0x100u /* established */
#define TEX_COLTAB_UPLOAD_LAST                       0xfu /* established */
#define TEX_COLTAB_UPLOAD_SHIFT                      0x4u /* established */
#define TEX_COLTAB_UPLOAD_WORDS                      0x10u /* established */
#define TEX_COLTAB_WORD_MASK                         0xfu /* established */
#define TEX_DETAIL_COUNT_MAX                         0xfu /* established */
#define TEX_DETAIL_FIRST                             0x31u /* established */
#define TEX_ENV_WORDS                                0x5u /* established */
#define TEX_FMT_INDEX_MAX_USED                       0x31u /* established */
#define TEX_LEVEL_TABLE_ENTRIES                      0x40u /* established */
#define TEX_LOD_BITS                                 0xeu /* established */
#define TEX_LOD_LIMIT                                0xfu /* established */
#define TEX_LOD_MAX_DEFAULT                          0xf00u /* established */
#define TEX_LOD_MIN_DEFAULT                          0x3100u /* established */
#define TEX_LOD_WORDS                                0x4u /* established */
#define TEX_MODE_WORDS                               0x7u /* established */
#define TEX_OFFSET_WORDS                             0x3u /* established */
#define TEX_OP_DETAIL                                0x3e40u /* established */
#define TEX_OP_FIRSTLEVEL                            0x406u /* established */
#define TEX_OP_LEVEL                                 0xe80u /* established */
#define TEX_OP_SCALE_BIAS                            0x203bu /* established */
#define TEX_OP_TARGET                                0x405u /* established */
#define TEX_OP_TEXENV                                0x141bu /* established */
#define TEX_OP_TEXLOD                                0x1013u /* established */
#define TEX_OP_TEXMODE                               0x1c16u /* established */
#define TEX_OP_TEXOFFSET                             0xc3eu /* established */
#define TEX_PIXCLASS_COUNT                           0x12u /* established */
#define TEX_PRIMARY_LAST                             0xfu /* established */
#define TEX_PRIMARY_LEVELS_MAX                       0x10u /* established */
#define TEX_SCRATCH_LEVEL                            0x3cu /* established */
#define TEX_SIZE_MAX                                 0x8000u /* established */
#define TEX_SLICE_STRIDE_BASE                        0x20u /* established */
#define TEX_TABLE_LAST                               0x3fu /* established */
#define TEX_TILE_TEXELS                              0x10u /* established */
#define TEX_UNUSED_FIRST                             0x10u /* established */
#define TEX_UNUSED_LAST                              0x30u /* established */

/* hand-written helper macros */
#include "../../devices/texture/helpers.h"

#endif /* TEX_GEN_H */
