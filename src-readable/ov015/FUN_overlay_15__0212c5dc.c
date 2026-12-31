// FUN_overlay_15__0212c5dc - readable. matched: src/ov015/FUN_overlay_15__0212c5dc.c
/* Position the IP input caret sprite under the active octet. */
#define OV_SELF_0212C5DC
#define OV015A_V_G_WIFIPLAYA_ERRORCODETABLE_1
#define OV015A_V_G_WIFIPLAYA_IPINPUTSTATE_2
#include "psz_ov015_a.h"

void WifiPlayA_IpInputUpdateCaret(void) {
    struct WifiPlayA_Obj_0212C5DC *o = g_WifiPlayA_IpInputState;
    int idx = o->idx;
    unsigned int v;
    unsigned int *dst;
    if (idx > 3)
        idx = 3;
    v = ((unsigned int)g_WifiPlayA_ErrorCodeTable[idx * 3 + 2] << 23) >> 7;
    dst = o->reg;
    *dst = v | ((*dst & 0xfe00ff00u) | 0x28u);
}
