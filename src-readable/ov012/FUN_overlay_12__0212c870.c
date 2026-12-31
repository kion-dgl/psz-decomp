// FUN_overlay_12__0212c870 - readable. matched: src/ov012/FUN_overlay_12__0212c870.c
/* Construct the dual-surface text manager and initialize its primary canvas. */
#define OV_SELF_0212C870
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CityFacB_TextMgr_Ctor(int *ctx, int mode) {
    ctx[0] = mode;
    PaletteFade_Ctor(ctx + 1);
    PaletteFade_Ctor(ctx + 16);
    int flag = OV_BOOL_TEST((mode != 0));
    T cfg = g_CityFacB_MainTextCanvasDesc;
    cfg.w[7] = flag;
    TextCanvas_InitFromDesc(ctx + 1, &cfg);
    TextBoxCanvas_ClearSurface(ctx + 1, 0);
    return ctx;
}

#ifdef __cplusplus
}
#endif
