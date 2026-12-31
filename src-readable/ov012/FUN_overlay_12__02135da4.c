// FUN_overlay_12__02135da4 - readable. matched: src/ov012/FUN_overlay_12__02135da4.c
/* Tear down the Photon Collector's canvases, info window, banners, sprites, and BG layers. */
#define OV_SELF_02135DA4
#include "psz_ov012_c.h"

void * CityFacC_PhotonColl_Dtor(char *self)
{
    CityFacC_TextCanvas_Destroy();
    CityFacC_ShopInfoWin_DestroyGlobal();
    QuestBanner_DestroyGlobal();
    CityFacC_SpriteMgr_Destroy();
    CityFacC_ShopUi_DestroySprites();
    CityFacC_ShopBg_ClearMainBg3(self+4);
    CityFacC_ShopMsg_UnloadBank(self+8);
    CityFacC_ShopBg_Dtor(self+4);
    return self;
}
