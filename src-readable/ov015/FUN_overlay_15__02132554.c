// FUN_overlay_15__02132554 - readable. matched: src/ov015/FUN_overlay_15__02132554.c
/* Mark banner closing and schedule the reverse slide-out animation task. */
#define OV_SELF_02132554
#include "psz_ov015_b.h"

void WifiPlayB_StartBannerSlideOut(void) {
    unsigned int **g=g_WifiPlayB_BannerCtx;
    void *task;
    (OV_U8PTR(g[1]))[24]=1;
    task=WifiPlayB_SpawnTask(0, OV015B_SYM_VPTR(WifiPlayB_BannerSlideOutStep0), 0, 120);
    g[1][5]=OV_U32(task);
}
