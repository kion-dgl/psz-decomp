// FUN_overlay_12__02120fe4 - readable. matched: src/ov012/FUN_overlay_12__02120fe4.c
/* Ensure quest overlay and battle sprite cache slots are loaded when active. */
#define OV_SELF_02120FE4
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
void CityFacA_HubEnsureQuestCache(void) {
    if (OV012A_IS_NZ(OV_BOOL_TEST(OV012A_IS_NZ(g_CityFacA_HubQuestCacheFlag)))) {
        QuestOverlay_EnsureLoaded(G8PopupFont_GetBank());
        QuestSpriteCache_EnsureBattle(G8PopupFont_GetBank());
    }
}
#ifdef __cplusplus
}
#endif
