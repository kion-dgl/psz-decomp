// FUN_overlay_12__0212ffc4 - readable. matched: src/ov012/FUN_overlay_12__0212ffc4.c
/* Render the active item catalog view (category list or item detail list) when focused. */
#define OV_SELF_0212FFC4
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_ItemCatalog_Render(int *ctx)
{
    if (OV_BOOL_TEST(g_CityFacC_FocusedTaskId == ctx[2])) {
        CityFacC_SpriteMgr_ApplyCommonCells();
        switch (ctx[17]) {
        case 0: CityFacC_ItemCatalog_DrawCategoryList(ctx); break;
        case 1: CityFacC_ItemCatalog_DrawItemList(ctx); break;
        }
    }
}

#ifdef __cplusplus
}
#endif
