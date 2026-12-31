// FUN_overlay_15__02135c44 - readable. matched: src/ov015/FUN_overlay_15__02135c44.c
/* Return nonzero while a fade task is active on the selected screen. */
#define OV_SELF_02135C44
#include "psz_ov015_b.h"

unsigned int WifiPlayB_IsScreenFading(int mode) {
    char *p;
    if(mode==1)p=*g_WifiPlayB_FadeCtx;
    else p=*g_WifiPlayB_FadeCtx+12;
    return *OV_U8PTR((p+9));
}
