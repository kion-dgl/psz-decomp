// FUN_overlay_18__02122540 - readable. matched: src/ov018/FUN_overlay_18__02122540.c
/* Destroy the 2D backdrop preview manager, freeing active background and portrait animations. */
#define OV_SELF_02122540
#include "psz_ov018.h"

void *WirelessMenu_BackdropDtor(int *backdrop)
{
    backdrop[0] = OV_U32(g_WirelessMenu_BackdropVtable);
    if (backdrop[3] != -1)
        WirelessMenu_AnimDestroy(backdrop[3]);
    if (backdrop[4] != -1)
        WirelessMenu_AnimDestroy(backdrop[4]);
    UiV6_TouchMenuBaseDtor(backdrop + 1);
    return backdrop;
}
