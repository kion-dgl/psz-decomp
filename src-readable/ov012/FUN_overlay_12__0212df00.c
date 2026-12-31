// FUN_overlay_12__0212df00 - readable. matched: src/ov012/FUN_overlay_12__0212df00.c
/* Dispatch creation of the selected Collector sub-view after fade-out. */
#define OV_SELF_0212DF00
#include "psz_ov012_b.h"

void CityFacB_CatalogHub_OnStateChange(unsigned int *self) {
    if (self[16] == 0) {
        CityFacB_CatalogHub_SetupScreen(self);
        self[16] = 1;
    } else if (self[16] == 2) {
        CityFacB_CatalogHub_ReleaseMenuGfx(self);
        switch (self[17]) {
        case 0: self[28] = CityFacB_ItemCatalog_Create(self); break;
        case 1: self[28] = CityFacB_QuestCatalog_Create(self); break;
        case 2: self[28] = CityFacB_Bestiary_Create(self); break;
        case 3: self[28] = CityFac_WeaponCatalog_Create(self); break;
        case 4: self[28] = CityFac_PlayRecord_Create(self); break;
        case 5: self[28] = CityFac_TitleList_Create(self); break;
        case 6:
        default: self[28] = CityFac_VisualRecord_Create(self); break;
        }
    }
    if (self[16] == 3) CityFac_Task_MarkDone(self);
}
