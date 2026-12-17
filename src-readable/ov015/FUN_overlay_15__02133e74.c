// FUN_overlay_15__02133e74 - readable. matched: src/ov015/FUN_overlay_15__02133e74.c
/* Start WM parent mode, reset AID bitmasks, and record any immediate error. */
#define OV_SELF_02133E74
#include "psz_ov015_b.h"

int WifiPlayB_WmStartParent(void){
    unsigned state=*OV_U32PTR((g_WifiPlayB_WmMgrCtx[1]+ 64));
    if(state-4<=2)return 1;
    state=WM_PowerOn(OV015B_SYM_VPTR(WifiPlayB_WmParentCallback));
    if(state!=2){
        WifiPlayB_WmRecordError(state);
        return 0;
    }
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx[1]+ 80))=0;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx[1]+ 82))=1;
    return 1;
}
