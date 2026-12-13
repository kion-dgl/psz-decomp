// FUN_overlay_17__0211fa3c - readable. matched: src/ov017/FUN_overlay_17__0211fa3c.c
/* Align a texture asset size to 32 bytes, populate channel 0 transfer state, and upload to VRAM. */
#define OV_SELF_0211FA3C
#include "psz_ov017.h"

unsigned int StorySprite_UploadTexture(
    char *sprite,
    unsigned int src_addr,
    unsigned int byte_size,
    unsigned int dst_vram,
    unsigned int vram_kind)
{
    unsigned int aligned_size = (byte_size + 31) & ~31u;

    OV17_U32_OFF(sprite, 0x2bb8) = src_addr;
    OV17_U32_OFF(sprite, 0x2bb4) = dst_vram;
    OV17_U32_OFF(sprite, 0x2bbc) = aligned_size;
    OV17_U32_OFF(sprite, 0x2bb0) = vram_kind;
    OV17_U32_OFF(sprite, 0x2bd8) = StorySprite_UploadVramChunked(sprite, OV17_RAW_OFF(sprite, 0x2bb0));
    return aligned_size;
}
