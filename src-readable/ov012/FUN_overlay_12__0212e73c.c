// FUN_overlay_12__0212e73c - readable. matched: src/ov012/FUN_overlay_12__0212e73c.c
/* Configure the scroll list for the top-level Quest category picker. */
#define OV_SELF_0212E73C
#include "psz_ov012_b.h"

void CityFacB_QuestCatalog_ShowCategories(int *ctx) {
    int c = ctx[24];
    int b = ctx[23];
    ctx[133] = 0;
    CityFac_ScrollState_Configure(ctx + 130, b, 5, c);
    ctx[17] = 0;
    ctx[135] = 1;
}
