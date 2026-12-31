// FUN_overlay_15__02134e28 - readable. matched: src/ov015/FUN_overlay_15__02134e28.c
/* Initialize multiboot parent subsystem with session buffer and TGID. */
#define OV_SELF_02134E28
#include "psz_ov015_b.h"

void WifiPlayB_SessionInitMbParent(void){
    char *state=g_WifiPlayB_SessionCtx;
    WifiPlayB_MbParentInit(*OV015B_VPPTR((state+2760)),*OV_U16PTR((state+1608)));
}
