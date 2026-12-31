// FUN_overlay_12__0212e8a4 - readable. matched: src/ov012/FUN_overlay_12__0212e8a4.c
/* Render Quest Record scrollbar, cursor, Wi-Fi badge, and text list. */
#define OV_SELF_0212E8A4
#include "psz_ov012_b.h"

void CityFacB_QuestCatalog_Draw(int *self) {
    Draw sprite;
    int active=(g_CityFacB_CatalogUiState==self[2]);
    if(active) {
        CityFac_GfxBank_SyncReady();
        CityFacB_CatalogUi_DrawWifiIcon();
        CityFacB_CatalogUi_DrawListScrollbar(self+130,0);
        CityFacB_CatalogUi_DrawListCursor(self+130,0);
        vec16_zero(&sprite);
        G10_IconApplyDefaults(&sprite);
        sprite.x=0;
        sprite.y=0x5000;
        sprite.a=1;
        SubHudSprite_Submit(&sprite,CityFac_GfxBank_GetHandle(4));
        switch(self[17]) {
        case 0:
            CityFacB_QuestCatalog_DrawCategoryNames(self);
            break;
        case 1:
            CityFacB_QuestCatalog_DrawQuestNames(self);
            break;
        }
    }
}
