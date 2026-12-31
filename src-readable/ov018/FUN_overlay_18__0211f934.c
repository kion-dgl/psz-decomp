// FUN_overlay_18__0211f934 - readable. matched: src/ov018/FUN_overlay_18__0211f934.c
/* Construct a 2D animation player instance and install its derived vtable. */
#define OV_SELF_0211F934
#include "psz_ov018.h"

void *WirelessMenu_AnimPlayerCtor(unsigned int *player)
{
    WirelessMenu_AnimBaseCtor(player);
    player[0] = OV_U32(g_WirelessMenu_AnimPlayerVtable);
    player[2809] = 0;
    return player;
}
