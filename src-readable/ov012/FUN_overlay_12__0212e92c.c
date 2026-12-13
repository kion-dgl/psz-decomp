// FUN_overlay_12__0212e92c - readable. matched: src/ov012/FUN_overlay_12__0212e92c.c
/* Draw the list of unlocked Quest categories onto the main text canvas. */
#define OV_SELF_0212E92C
#include "psz_ov012_b.h"

void CityFacB_QuestCatalog_DrawCategoryNames(char *obj) {
    int i;
    if(*OV_S32PTR((obj+540))) {
        *OV_S32PTR((obj+540))=0;
        CityFacB_TextMgr_ClearMain();
        if(*OV_S32PTR((obj+92))<=0)CityFacB_CatalogUi_DrawCenteredNotice(CityFacB_CatalogMgr_LookupMsg(0,16),2);
        for(i=0;i<*OV_S32PTR((obj+92));i++)CityFacB_TextMgr_DrawMainControlStr(CityFacB_CatalogMgr_LookupMsg(2,*OV_S32PTR((obj+72+4*i))),51,16*i+69,2);
    }
}
