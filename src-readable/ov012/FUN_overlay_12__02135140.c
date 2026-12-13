// FUN_overlay_12__02135140 - readable. matched: src/ov012/FUN_overlay_12__02135140.c
/* Create the facility sprite manager and preload shop UI sprites and battle font cache. */
#define OV_SELF_02135140
#include "psz_ov012_c.h"

void CityFacC_ShopUi_InitSprites(void)
{
    CityFacC_SpriteMgr_Create(0);
    CityFacC_SpriteMgr_LoadSlot(6);
    QuestOverlay_EnsureLoaded(G8PopupFont_GetBank());
    QuestSpriteCache_EnsureBattle(G8PopupFont_GetBank());
}
