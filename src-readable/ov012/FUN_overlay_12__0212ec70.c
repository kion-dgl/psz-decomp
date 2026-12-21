// FUN_overlay_12__0212ec70 - readable. matched: src/ov012/FUN_overlay_12__0212ec70.c
/* Clear sub-screen text and release both Quest preview sprite handles. */
#define OV_SELF_0212EC70
#include "psz_ov012_b.h"

void *CityFacB_QuestPreview_ReleaseAssets(char *ctx) {
    CityFacB_TextMgr_ClearSubAndVram();
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),ctx);
    G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),ctx+4);
    return ctx;
}
