// FUN_overlay_12__0212eaa8 - readable. matched: src/ov012/FUN_overlay_12__0212eaa8.c
/* Return from the quest list to categories, or close the Quest Record view. */
#define OV_SELF_0212EAA8
#include "psz_ov012_b.h"

int CityFacB_QuestCatalog_OnCancel(unsigned char *ctx) {
    if(*OV_S32PTR((ctx+64))!=1)return 0;
    if(*OV_S32PTR((ctx+68))==0) {
        *OV_S32PTR((ctx+64))=2;
        CityFac_Task_RequestClose(ctx,1);
    } else {
        CityFacB_TextMgr_ClearSub();
        *OV_S32PTR((ctx+552))=-1;
        CityFacB_QuestCatalog_ShowCategories(ctx);
    }
    return 1;
}
