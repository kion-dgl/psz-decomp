// FUN_overlay_18__02120a88 - readable. matched: src/ov018/FUN_overlay_18__02120a88.c
/* Configure the player's texture VRAM transfer descriptor and upload texture data. */
#define OV_SELF_02120A88
#include "psz_ov018.h"

unsigned int WirelessMenu_AnimUploadTexture(char *player, unsigned int src_addr, unsigned int byte_len,
                                            unsigned int vram_off, unsigned int transfer_kind)
{
    unsigned int aligned_len = (byte_len + 31) & ~31u;
    OV_U32_AT(player, 11192) = src_addr;
    OV_U32_AT(player, 11188) = vram_off;
    OV_U32_AT(player, 11196) = aligned_len;
    OV_U32_AT(player, 11184) = transfer_kind;
    OV_U32_AT(player, 11224) = WirelessMenu_AnimUploadVramChunked(player, player + 11184);
    return aligned_len;
}
