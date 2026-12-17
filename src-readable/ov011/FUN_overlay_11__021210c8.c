// FUN_overlay_11__021210c8 - readable. matched: src/ov011/FUN_overlay_11__021210c8.c
/* Align palette size to 32 bytes, populate channel 1 VRAM request, and submit palette upload. */
#define OV_SELF_021210C8
#include "psz_ov011.h"

unsigned int CharCreate_AnimUploadPltt(char *player, unsigned int src_addr, unsigned int byte_size,
                                       unsigned int vram_offset, unsigned int bank_kind)
{
    unsigned int aligned_size = (byte_size + 31u) & ~31u;
    OV_U32_AT(player, 0x2bcc) = src_addr;
    OV_U32_AT(player, 0x2bc8) = vram_offset;
    OV_U32_AT(player, 0x2bd0) = aligned_size;
    OV_U32_AT(player, 0x2bc4) = bank_kind;
    OV_U32_AT(player, 0x2bdc) = CharCreate_AnimSubmitVramDma(player, player + 11204);
    return aligned_size;
}
