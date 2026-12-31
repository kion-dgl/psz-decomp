// FUN_overlay_12__0212ea84 - readable. matched: src/ov012/FUN_overlay_12__0212ea84.c
/* Drill down from the Quest category list into its cleared quest list. */
#define OV_SELF_0212EA84
#include "psz_ov012_b.h"

int CityFacB_QuestCatalog_OnConfirm(int *ctx) {
    if(ctx[16]!=1)return 0;
    if(ctx[17]==0&&ctx[23]>0) {
        CityFacB_QuestCatalog_ShowQuestList(ctx);
        return 1;
    }
    return 0;
}
