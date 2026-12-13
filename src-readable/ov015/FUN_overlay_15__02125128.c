// FUN_overlay_15__02125128 - readable. matched: src/ov015/FUN_overlay_15__02125128.c
/* Free all sprites and state memory for the bottom button banner. */
#define OV_SELF_02125128
#define OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_6
#define OV015A_V_WIFIPLAYB_HEAPFREE_1
#define OV015A_V_WIFIPLAYB_TASKDESTROYSELF_1
#include "psz_ov015_a.h"

void WifiPlayA_FooterBarCleanupTask(void *task) {
    int i;
    void *v;
    WifiPlayB_TaskDestroySelf(0,task);
    v=(*OV_PTR(void ***, (&g_WifiPlayA_FooterBarState)))[4];
    if(v)WifiPlayB_TaskDestroySelf(0,v);
    for(i=0;i<2;i++) {
        v=(*OV_PTR(void ***, (&g_WifiPlayA_FooterBarState)))[i];
        if(v)WifiPlayB_SpriteDestroy(v);
    }
    WifiPlayB_SpriteDestroy((*OV_PTR(void ***, (&g_WifiPlayA_FooterBarState)))[2]);
    WifiPlayB_HeapFree(OV_VPTR((&g_WifiPlayA_FooterBarPtrAddr)));
}
