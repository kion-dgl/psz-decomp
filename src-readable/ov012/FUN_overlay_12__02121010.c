// FUN_overlay_12__02121010 - readable. matched: src/ov012/FUN_overlay_12__02121010.c
/* Release quest overlay sprite cache slots when the hub flag is active. */
#define OV_SELF_02121010
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
void CityFacA_HubReleaseQuestCache(void) {
    if (OV012A_IS_NZ(OV_BOOL_TEST(OV012A_IS_NZ(g_CityFacA_HubQuestCacheFlag)))) {
        QuestSpriteCache_ReleaseSlot0(G8PopupFont_GetBank());
        QuestSpriteCache_ReleaseSlot1(G8PopupFont_GetBank());
    }
}
#ifdef __cplusplus
}
#endif
