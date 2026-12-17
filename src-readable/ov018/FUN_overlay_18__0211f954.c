// FUN_overlay_18__0211f954 - readable. matched: src/ov018/FUN_overlay_18__0211f954.c
/* Destroy a 2D animation player and release its loaded archive buffer. */
#define OV_SELF_0211F954
#include "psz_ov018.h"

void *WirelessMenu_AnimPlayerDtor(unsigned int *player)
{
    player[0] = OV_U32(g_WirelessMenu_AnimPlayerVtable);
    if (player[2809]) {
        psz_delete_array(OV_VPTR(player[2809]));
        player[2809] = 0;
    }
    return player;
}
