// FUN_overlay_15__02134a10 - readable. matched: src/ov015/FUN_overlay_15__02134a10.c
/* Assign WM work pointer, fetch next TGID, copy payload header, and reset seq. */
#define OV_SELF_02134A10
#include "psz_ov015_b.h"

void WifiPlayB_SessionPrepareParams(void) {
    WifiPlayB_WmSetWorkPtr(*OV_U32PTR(((g_WifiPlayB_SessionCtx.field_0)+2760)));
    (g_WifiPlayB_SessionCtx.field_0)[2704]=1;
    *OV_U16PTR(((g_WifiPlayB_SessionCtx.field_0)+1608))=WM_GetNextTgid();
    AT1_MI_CpuCopy8(*OV015B_VPPTR(((g_WifiPlayB_SessionCtx.field_0)+2724)), (g_WifiPlayB_SessionCtx.field_0)+2640, 64);
    (g_WifiPlayB_SessionCtx.field_0)[2707]=0;
    *OV_U32PTR(((g_WifiPlayB_SessionCtx.field_0)+516))=0;
    ++*OV_U16PTR(((g_WifiPlayB_SessionCtx.field_0)+1608));
}
