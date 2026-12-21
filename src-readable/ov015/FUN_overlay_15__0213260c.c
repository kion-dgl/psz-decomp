// FUN_overlay_15__0213260c - readable. matched: src/ov015/FUN_overlay_15__0213260c.c
/* Return nonzero while the banner animation task pointer is active. */
#define OV_SELF_0213260C
#include "psz_ov015_b.h"

int WifiPlayB_IsBannerAnimating(void) {
    unsigned int *p=(OV015B_U32PPTR(OV015B_SYM_U32_0(g_WifiPlayB_BannerCtx)))[1];
    return p[5]!=0;
}
