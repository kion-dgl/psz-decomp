// FUN_overlay_18__0211f97c - readable. matched: src/ov018/FUN_overlay_18__0211f97c.c
/* Deleting destructor for a 2D animation player instance. */
#define OV_SELF_0211F97C
#include "psz_ov018.h"

void *WirelessMenu_AnimPlayerDeletingDtor(unsigned int *player)
{
    player[0] = OV_U32(g_WirelessMenu_AnimPlayerVtable);
    if (player[2809]) {
        psz_delete_array(OV_VPTR(player[2809]));
        player[2809] = 0;
    }
    psz_delete(player);
    return player;
}
