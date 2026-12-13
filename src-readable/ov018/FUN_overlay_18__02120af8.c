// FUN_overlay_18__02120af8 - readable. matched: src/ov018/FUN_overlay_18__02120af8.c
/* Initialize the animation player base state, matrix stack buffer, and command buffers. */
#define OV_SELF_02120AF8
#include "psz_ov018.h"

void *WirelessMenu_AnimBaseCtor(unsigned char *player)
{
    OV_U32_AT(player, 0) = OV_U32(g_WirelessMenu_AnimBaseVtable);
    OV_U32_AT(player, 904) = 0;
    OV_U32_AT(player, 908) = 0;
    OV_U32_AT(player, 912) = 0;
    OV_U32_AT(player, 916) = 0;
    OV_U32_AT(player, 920) = 0;
    OV_U32_AT(player, 924) = 0;
    OV_U32_AT(player, 11168) = 0;
    OV_U32_AT(player, 11172) = 0;
    OV_U32_AT(player, 11176) = 0;
    OV_U32_AT(player, 11180) = 0;
    Mem_FillZeroBytes(player + 928, 0, 10240);
    Mem_FillZeroBytes(player + 11184, 0, 20);
    Mem_FillZeroBytes(player + 11204, 0, 20);
    OV_U32_AT(player, 11224) = 0;
    OV_U32_AT(player, 11228) = 0;
    Mem_FillZeroBytes(player + 4, 0, 896);
    OV_U32_AT(player, 900) = 0;
    OV_U32_AT(player, 11232) = 0;
    return player;
}
