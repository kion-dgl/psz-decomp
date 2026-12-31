// FUN_overlay_18__02120ac0 - readable. matched: src/ov018/FUN_overlay_18__02120ac0.c
/* Configure the player's palette VRAM transfer descriptor and upload palette data. */
#define OV_SELF_02120AC0
#include "psz_ov018.h"

unsigned int WirelessMenu_AnimUploadPalette(char *player, unsigned int src_addr, unsigned int byte_len,
                                            unsigned int vram_off, unsigned int transfer_kind)
{
    unsigned int aligned_len = (byte_len + 31) & ~31u;
    OV_U32_AT(player, 11212) = src_addr;
    OV_U32_AT(player, 11208) = vram_off;
    OV_U32_AT(player, 11216) = aligned_len;
    OV_U32_AT(player, 11204) = transfer_kind;
    OV_U32_AT(player, 11228) = WirelessMenu_AnimUploadVramChunked(player, player + 11204);
    return aligned_len;
}
