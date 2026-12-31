// FUN_overlay_17__0211fa74 - readable. matched: src/ov017/FUN_overlay_17__0211fa74.c
/* Align a palette asset size to 32 bytes, populate channel 1 transfer state, and upload to VRAM. */
#define OV_SELF_0211FA74
#include "psz_ov017.h"

unsigned int StorySprite_UploadPalette(
    char *sprite,
    unsigned int src_addr,
    unsigned int byte_size,
    unsigned int dst_vram,
    unsigned int vram_kind)
{
    unsigned int aligned_size = (byte_size + 31) & ~31u;

    OV17_U32_OFF(sprite, 0x2bcc) = src_addr;
    OV17_U32_OFF(sprite, 0x2bc8) = dst_vram;
    OV17_U32_OFF(sprite, 0x2bd0) = aligned_size;
    OV17_U32_OFF(sprite, 0x2bc4) = vram_kind;
    OV17_U32_OFF(sprite, 0x2bdc) = StorySprite_UploadVramChunked(sprite, OV17_RAW_OFF(sprite, 0x2bc4));
    return aligned_size;
}
