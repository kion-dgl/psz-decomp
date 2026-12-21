// FUN_overlay_11__02121100 - readable. matched: src/ov011/FUN_overlay_11__02121100.c
/* Construct the base 2D-in-3D animation player, installing its vtable and zeroing command and matrix buffers. */
#define OV_SELF_02121100
#include "psz_ov011.h"

void *CharCreate_AnimBaseCtor(unsigned char *player)
{
    OV_VPTR_AT(player, 0) = g_CharCreate_AnimBaseVtable;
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
    Mem_FillZeroBytes(OV_OFF_PTR(player, 0x3a0), 0, 0x2800);
    Mem_FillZeroBytes(OV_OFF_PTR(player, 0x2bb0), 0, 20);
    Mem_FillZeroBytes(OV_OFF_PTR(player, 0x2bc4), 0, 20);
    OV_U32_AT(player, 0x2bd8) = 0;
    OV_U32_AT(player, 0x2bdc) = 0;
    Mem_FillZeroBytes(player + 4, 0, 896);
    OV_U32_AT(player, 0x384) = 0;
    OV_U32_AT(player, 0x2be0) = 0;
    return player;
}
