// FUN_overlay_12__02130a4c - readable. matched: src/ov012/FUN_overlay_12__02130a4c.c
/* Render the play-record category list or detailed record ranking view when focused. */
#define OV_SELF_02130A4C
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_PlayRecord_Render(int *ctx)
{
    if (OV_BOOL_TEST(g_CityFacC_FocusedTaskId == ctx[2])) {
        CityFacC_SpriteMgr_ApplyCommonCells();
        switch (ctx[17]) {
        case 0: CityFacC_PlayRecord_DrawCategoryList(ctx); break;
        case 1: CityFacC_PlayRecord_DrawRecordList(ctx); break;
        }
    }
}

#ifdef __cplusplus
}
#endif
