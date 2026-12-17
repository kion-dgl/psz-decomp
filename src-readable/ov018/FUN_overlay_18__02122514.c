// FUN_overlay_18__02122514 - readable. matched: src/ov018/FUN_overlay_18__02122514.c
/* Construct the 2D backdrop preview manager, resetting animation handles and display registers. */
#define OV_SELF_02122514
#include "psz_ov018.h"

void *WirelessMenu_BackdropCtor(unsigned int *backdrop)
{
    backdrop[0] = OV_U32(g_WirelessMenu_BackdropVtable);
    G2dBgLayer_Ctor(backdrop + 1);
    backdrop[2] = 0;
    backdrop[3] = ~0u;
    backdrop[4] = ~0u;
    backdrop[5] = ~0u;
    backdrop[6] = 0;
    WirelessMenu_BackdropSetupDisplay(backdrop);
    return backdrop;
}
