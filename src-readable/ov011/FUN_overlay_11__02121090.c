// FUN_overlay_11__02121090 - readable. matched: src/ov011/FUN_overlay_11__02121090.c
/* Align texture size to 32 bytes, populate channel 0 VRAM request, and submit texture upload. */
#define OV_SELF_02121090
#include "psz_ov011.h"

unsigned int CharCreate_AnimUploadTex(char *player, unsigned int src_addr, unsigned int byte_size,
                                      unsigned int vram_offset, unsigned int bank_kind)
{
    unsigned int aligned_size = (byte_size + 31u) & ~31u;
    OV_U32_AT(player, 0x2bb8) = src_addr;
    OV_U32_AT(player, 0x2bb4) = vram_offset;
    OV_U32_AT(player, 0x2bbc) = aligned_size;
    OV_U32_AT(player, 0x2bb0) = bank_kind;
    OV_U32_AT(player, 0x2bd8) = CharCreate_AnimSubmitVramDma(player, player + 11184);
    return aligned_size;
}
