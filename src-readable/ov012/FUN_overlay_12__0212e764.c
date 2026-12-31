// FUN_overlay_12__0212e764 - readable. matched: src/ov012/FUN_overlay_12__0212e764.c
/* Configure the scroll list for cleared quests inside the chosen category. */
#define OV_SELF_0212E764
#include "psz_ov012_b.h"

void CityFacB_QuestCatalog_ShowQuestList(struct S *ctx) {
    int i = ctx->fld_210;
    ctx->fld_60 = i;
    CityFac_ScrollState_Configure(&ctx->fld_208, ctx->arr2[ctx->arr1[i]], 5, 0);
    ctx->fld_44 = 1;
    ctx->f21c = 1;
}
