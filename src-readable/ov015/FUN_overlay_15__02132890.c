// FUN_overlay_15__02132890 - readable. matched: src/ov015/FUN_overlay_15__02132890.c
/* Return 1 if the banner state is absent or not currently closing. */
#define OV_SELF_02132890
#include "psz_ov015_b.h"

int WifiPlayB_IsBannerReady(void) {
    unsigned char *p=(OV015B_U8PPTR(OV015B_SYM_U32_0(g_WifiPlayB_BannerCtx)))[1];
    if(!p)return 1;
    if(!p[24])return 1;
    return 0;
}
