// FUN_overlay_15__02135164 - readable. matched: src/ov015/FUN_overlay_15__02135164.c
/* Zero send and receive packet buffers and point tx cursor to buffer base. */
#define OV_SELF_02135164
#include "psz_ov015_b.h"

void WifiPlayB_SessionClearPacketBufs(void) {
    AT1_MI_CpuFill8(OV_CPTR(*OV015B_VPPTR(g_WifiPlayB_SessionCtx))+256, 0, 256);
    AT1_MI_CpuFill8(*OV015B_VPPTR(g_WifiPlayB_SessionCtx), 0, 256); {
        char *p=*OV015B_CPPPTR(g_WifiPlayB_SessionCtx);
        *OV015B_VPPTR((p+ 2736))=p;
    }
}
