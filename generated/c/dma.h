/* generated from devices/dma/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 a4fd7db7f7982dd5eabe0957fe602a622267cf962f07227bade395084a8f3243 */
/* VPro (Odyssey) "Buzz" graphics ASIC: host DMA engine */
#ifndef DMA_GEN_H
#define DMA_GEN_H

#include <stdint.h>


/*
 * Header word 7 as the descriptor builder leaves it. The kernel forces the
 * top byte before it builds descriptors: bits 29, 28 and 25 always set (meaning
 * unknown),
 * bit 24 set for a board-to-host transfer, bits 27 and 30 kept from the
 * caller. Bits 24, 27 and 30 are the same bits as WRITE_HEADER.read_dir,
 * WRITE_HEADER.transform and WRITE_HEADER.differs in generated/c/buzz.h. Bit 31
 * is added
 * by the builder to the last descriptor of a board-to-host request.
 *
 * The word is at byte 28 of the entry. Its bits 18:16 give host bytes a
 * pixel through the driver's table 2, 4, 8, 16, 12, 1, 6, 3 (codes 0 to 7).
 * For each entry the builder also rewrites header word 1 (x in the low half,
 * y in the high half), word 3 (width low, height high) and word 6 bits 19:0
 * (row length in bytes); word 5 is the gap in host memory after each row.
 */
/* word ENTRY_W7: 32 bits; odsy binary analysis of the shipped kernel DMA
 * routines */
#define DMA_ENTRY_W7_WIDTH                           32 /* inferred */
#define DMA_ENTRY_W7_IRQ_AFTER_SHIFT                 31 /* inferred */
#define DMA_ENTRY_W7_IRQ_AFTER_MASK                  0x1u
#define DMA_ENTRY_W7_IRQ_AFTER_INPLACE (DMA_ENTRY_W7_IRQ_AFTER_MASK << DMA_ENTRY_W7_IRQ_AFTER_SHIFT)
#define DMA_ENTRY_W7_DIFFERS_SHIFT                   30 /* established */
#define DMA_ENTRY_W7_DIFFERS_MASK                    0x1u
#define DMA_ENTRY_W7_DIFFERS_INPLACE (DMA_ENTRY_W7_DIFFERS_MASK << DMA_ENTRY_W7_DIFFERS_SHIFT)
#define DMA_ENTRY_W7_FIXED29_SHIFT                   29 /* established */
#define DMA_ENTRY_W7_FIXED29_MASK                    0x1u
#define DMA_ENTRY_W7_FIXED29_INPLACE (DMA_ENTRY_W7_FIXED29_MASK << DMA_ENTRY_W7_FIXED29_SHIFT)
#define DMA_ENTRY_W7_FIXED28_SHIFT                   28 /* established */
#define DMA_ENTRY_W7_FIXED28_MASK                    0x1u
#define DMA_ENTRY_W7_FIXED28_INPLACE (DMA_ENTRY_W7_FIXED28_MASK << DMA_ENTRY_W7_FIXED28_SHIFT)
#define DMA_ENTRY_W7_TRANSFORM_SHIFT                 27 /* established */
#define DMA_ENTRY_W7_TRANSFORM_MASK                  0x1u
#define DMA_ENTRY_W7_TRANSFORM_INPLACE (DMA_ENTRY_W7_TRANSFORM_MASK << DMA_ENTRY_W7_TRANSFORM_SHIFT)
#define DMA_ENTRY_W7_TRANSFORM_PLAIN                 0 /* established */
#define DMA_ENTRY_W7_TRANSFORM_TRANSFORM             1 /* established */
#define DMA_ENTRY_W7_FIXED25_SHIFT                   25 /* established */
#define DMA_ENTRY_W7_FIXED25_MASK                    0x1u
#define DMA_ENTRY_W7_FIXED25_INPLACE (DMA_ENTRY_W7_FIXED25_MASK << DMA_ENTRY_W7_FIXED25_SHIFT)
#define DMA_ENTRY_W7_READ_DIR_SHIFT                  24 /* established */
#define DMA_ENTRY_W7_READ_DIR_MASK                   0x1u
#define DMA_ENTRY_W7_READ_DIR_INPLACE (DMA_ENTRY_W7_READ_DIR_MASK << DMA_ENTRY_W7_READ_DIR_SHIFT)
#define DMA_ENTRY_W7_READ_DIR_WRITE                  0 /* established */
#define DMA_ENTRY_W7_READ_DIR_READ                   1 /* established */

/*
 * First of the four kick words and a command word: bits 13:10 read as 3,
 * the count of words that follow (KICK_A_LO, KICK_B_HI, KICK_B_LO). The
 * driver sends the four as two 64-bit stores to the start of the command
 * FIFO port's window, KICK_A_HI:KICK_A_LO then KICK_B_HI:KICK_B_LO, each
 * followed by `sync`. The address they carry is the entry's physical
 * address, bits 47:0.
 */
/* word KICK_A_HI: 32 bits; odsy binary analysis of the shipped kernel DMA
 * routines */
#define DMA_KICK_A_HI_WIDTH                          32 /* established */
#define DMA_KICK_A_HI_ID_SHIFT                       0 /* established */
#define DMA_KICK_A_HI_ID_MASK                        0xfffu
#define DMA_KICK_A_HI_ID_INPLACE (DMA_KICK_A_HI_ID_MASK << DMA_KICK_A_HI_ID_SHIFT)
#define DMA_KICK_A_HI_ID_PLAIN                       3585 /* established */
#define DMA_KICK_A_HI_ID_VARIANT                     3587 /* established */

/* word KICK_A_LO: 32 bits; odsy binary analysis of the shipped kernel DMA
 * routines */
#define DMA_KICK_A_LO_WIDTH                          32 /* established */
#define DMA_KICK_A_LO_ADDR_HI_SHIFT                  23 /* established */
#define DMA_KICK_A_LO_ADDR_HI_MASK                   0x7fu
#define DMA_KICK_A_LO_ADDR_HI_INPLACE (DMA_KICK_A_LO_ADDR_HI_MASK << DMA_KICK_A_LO_ADDR_HI_SHIFT)
#define DMA_KICK_A_LO_ADDR_LO_SHIFT                  0 /* established */
#define DMA_KICK_A_LO_ADDR_LO_MASK                   0x1ffffu
#define DMA_KICK_A_LO_ADDR_LO_INPLACE (DMA_KICK_A_LO_ADDR_LO_MASK << DMA_KICK_A_LO_ADDR_LO_SHIFT)

/* word KICK_B_HI: 32 bits; odsy binary analysis of the shipped kernel DMA
 * routines */
#define DMA_KICK_B_HI_WIDTH                          32 /* established */
#define DMA_KICK_B_HI_ADDR_HI_SHIFT                  23 /* established */
#define DMA_KICK_B_HI_ADDR_HI_MASK                   0x7fu
#define DMA_KICK_B_HI_ADDR_HI_INPLACE (DMA_KICK_B_HI_ADDR_HI_MASK << DMA_KICK_B_HI_ADDR_HI_SHIFT)
#define DMA_KICK_B_HI_ADDR_LO_SHIFT                  0 /* established */
#define DMA_KICK_B_HI_ADDR_LO_MASK                   0x1ffffu
#define DMA_KICK_B_HI_ADDR_LO_INPLACE (DMA_KICK_B_HI_ADDR_LO_MASK << DMA_KICK_B_HI_ADDR_LO_SHIFT)

/* word KICK_B_LO: 32 bits; odsy binary analysis of the shipped kernel DMA
 * routines */
#define DMA_KICK_B_LO_WIDTH                          32 /* established */
#define DMA_KICK_B_LO_ZERO_SHIFT                     0 /* established */
#define DMA_KICK_B_LO_ZERO_MASK                      0xffffffffu
#define DMA_KICK_B_LO_ZERO_INPLACE (DMA_KICK_B_LO_ZERO_MASK << DMA_KICK_B_LO_ZERO_SHIFT)

/*
 * Page entry: 8 bytes, two words, one per run of host memory in order,
 * the first at byte 32 of the 128-byte entry. Read as one big-endian
 * doubleword, bits 63:16 are the run's host physical address and bits 15:0
 * the count, at most 16384. established as the arithmetic the page-list
 * builder performs. The count is bytes of row data only: the builder drops
 * the header's gap after each row without counting it, so a run's address
 * span is longer than its count when the gap is nonzero, and a gap that
 * runs past the end of a run moves the next entry's address on. The list
 * ends with an entry whose word 0 and count are zero.
 *   word 0  the physical address bits 47:16
 *   word 1  the physical address bits 15:0 in 31:16, the count in 15:0
 */
/* word PAGE_W0: 32 bits; odsy binary analysis of the shipped kernel DMA
 * routines */
#define DMA_PAGE_W0_WIDTH                            32 /* established */
#define DMA_PAGE_W0_ADDR_SHIFT                       0 /* established */
#define DMA_PAGE_W0_ADDR_MASK                        0xffffffffu
#define DMA_PAGE_W0_ADDR_INPLACE (DMA_PAGE_W0_ADDR_MASK << DMA_PAGE_W0_ADDR_SHIFT)

/* word PAGE_W1: 32 bits; odsy binary analysis of the shipped kernel DMA
 * routines */
#define DMA_PAGE_W1_WIDTH                            32 /* established */
#define DMA_PAGE_W1_ADDR_LO_SHIFT                    16 /* established */
#define DMA_PAGE_W1_ADDR_LO_MASK                     0xffffu
#define DMA_PAGE_W1_ADDR_LO_INPLACE (DMA_PAGE_W1_ADDR_LO_MASK << DMA_PAGE_W1_ADDR_LO_SHIFT)
#define DMA_PAGE_W1_COUNT_SHIFT                      0 /* established */
#define DMA_PAGE_W1_COUNT_MASK                       0xffffu
#define DMA_PAGE_W1_COUNT_INPLACE (DMA_PAGE_W1_COUNT_MASK << DMA_PAGE_W1_COUNT_SHIFT)

/*
 * Operand 0 of the tag word (block 0x25a), sent after the last kick of a
 * request. slot indexes 16-bit words in the software-sync buffer, whose
 * physical address the kernel stores to board 0x4034 (bits 47:32) and
 * 0x403c (bits 31:0). The board is inferred to store TAG_W1's low 16 bits,
 * big-endian, at that address plus twice the slot. flag set is inferred to
 * ask for a sync-source interrupt after the store.
 */
/* word TAG_W0: 32 bits; odsy binary analysis of the shipped kernel DMA routines
 */
#define DMA_TAG_W0_WIDTH                             32 /* inferred */
#define DMA_TAG_W0_FLAG_SHIFT                        15 /* established */
#define DMA_TAG_W0_FLAG_MASK                         0x1u
#define DMA_TAG_W0_FLAG_INPLACE (DMA_TAG_W0_FLAG_MASK << DMA_TAG_W0_FLAG_SHIFT)
#define DMA_TAG_W0_FLAG_SET                          1 /* established */
#define DMA_TAG_W0_SLOT_SHIFT                        0 /* inferred */
#define DMA_TAG_W0_SLOT_MASK                         0x7fffu
#define DMA_TAG_W0_SLOT_INPLACE (DMA_TAG_W0_SLOT_MASK << DMA_TAG_W0_SLOT_SHIFT)

/*
 * Operand 1 of the tag word. The tag counts requests modulo 128. The kernel
 * initialises the halfword in memory to 0xffff and takes a high byte of
 * 0x5a as a tag the board wrote.
 */
/* word TAG_W1: 32 bits; odsy binary analysis of the shipped kernel DMA routines
 */
#define DMA_TAG_W1_WIDTH                             32 /* established */
#define DMA_TAG_W1_MARKER_SHIFT                      8 /* established */
#define DMA_TAG_W1_MARKER_MASK                       0xffu
#define DMA_TAG_W1_MARKER_INPLACE (DMA_TAG_W1_MARKER_MASK << DMA_TAG_W1_MARKER_SHIFT)
#define DMA_TAG_W1_MARKER_TAG                        90 /* established */
#define DMA_TAG_W1_TAG_SHIFT                         0 /* established */
#define DMA_TAG_W1_TAG_MASK                          0xffu
#define DMA_TAG_W1_TAG_INPLACE (DMA_TAG_W1_TAG_MASK << DMA_TAG_W1_TAG_SHIFT)

#define DMA_DONE_FLAG_BIT                            0xbu /* established */
#define DMA_ENTRY_BYTES                              0x80u /* established */
#define DMA_ENTRY_HDR_BYTES                          0x20u /* established */
#define DMA_ENTRY_MAX_BYTES                          0x24000u /* established */
#define DMA_ENTRY_PAGES_MAX                          0xcu /* established */
#define DMA_KICK_ADDR_BITS                           0x30u /* established */
#define DMA_PAGE_CHUNK_BYTES                         0x4000u /* established */
#define DMA_PAGE_ENTRY_BYTES                         0x8u /* established */
#define DMA_TAG_CMD_COUNT                            0x2u /* established */
#define DMA_TAG_CMD_ID                               0x25au /* established */
#define DMA_TAG_CMD_LOW16                            0xa5au /* established */

#endif /* DMA_GEN_H */
