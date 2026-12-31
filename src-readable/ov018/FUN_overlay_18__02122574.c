// FUN_overlay_18__02122574 - readable. matched: src/ov018/FUN_overlay_18__02122574.c
/* Deleting destructor for the 2D backdrop preview manager. */
#define OV_SELF_02122574
#include "psz_ov018.h"

void *WirelessMenu_BackdropDeletingDtor(int *backdrop)
{
    backdrop[0] = OV_U32(g_WirelessMenu_BackdropVtable);
    if (backdrop[3] != -1)
        WirelessMenu_AnimDestroy(backdrop[3]);
    if (backdrop[4] != -1)
        WirelessMenu_AnimDestroy(backdrop[4]);
    UiV6_TouchMenuBaseDtor(backdrop + 1);
    psz_delete(backdrop);
    return backdrop;
}
