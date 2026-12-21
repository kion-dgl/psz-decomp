// FUN_overlay_12__0212103c - readable. matched: src/ov012/FUN_overlay_12__0212103c.c
/* Configure hub backgrounds, load assets, and ensure the quest sprite cache. */
#define OV_SELF_0212103C
#include "psz_ov012_a.h"

void CityFacA_HubInitScene(void *self){
    CityFacA_HubBgSetupMain(self);
    CityFacA_HubBgSetupSub(self);
    CityFacA_HubLoadAssets(self);
    CityFacA_HubEnsureQuestCache();
}
