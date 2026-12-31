// FUN_overlay_18__02120b9c - readable. matched: src/ov018/FUN_overlay_18__02120b9c.c
/* Deleting destructor for the animation player base class. */
#define OV_SELF_02120B9C
#include "psz_ov018.h"

char *WirelessMenu_AnimBaseDeletingDtor(char *player)
{
    psz_delete(player);
    return player;
}
