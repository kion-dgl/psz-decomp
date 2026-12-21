// FUN_overlay_15__02135d9c - readable. matched: src/ov015/FUN_overlay_15__02135d9c.c
/* Schedule a timed fade-wait task on the main fade slot if idle. */
#define OV_SELF_02135D9C
#include "psz_ov015_b.h"

int WifiPlayB_StartFadeWait(int value) {
    unsigned char *p=g_WifiPlayB_FadeCtx;
    if(p[9])return 0;
    *OV015B_VPPTR(p)=WifiPlayB_SpawnTask(1, OV_U32(g_WifiPlayB_FadeWaitThumbAddr), p, 200);
    *OV_S16PTR((p+4))=0;
    *OV_S16PTR((p+6))=value;
    p[9]=1;
    return 1;
}
