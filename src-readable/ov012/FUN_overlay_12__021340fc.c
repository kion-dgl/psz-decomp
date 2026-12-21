// FUN_overlay_12__021340fc - readable. matched: src/ov012/FUN_overlay_12__021340fc.c
/* Render either the extended multi-page stat panel or the standard ItemInfoWin panel. */
#define OV_SELF_021340FC
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_RenderPanel(int *self, int hidden)
{
    Draw sprite;
    if(self[88]) {
        if (!(OV_U8PTR(self))[316]) {
            if (!CityFacC_ItemStat_UpdateAndRender(self))
                hidden = 1;
        } else hidden = 1;
        self[90]=0;
    } else {
        ItemInfoSlot_CopyAndSetMeta(ItemInfoWin_GetInstance(),self+79,0,-1);
        ItemDescPanel_Render(ItemInfoWin_GetInstance(),OV_VPTR(self[84]));
    }
    if(!hidden) {
        vec16_zero(&sprite);
        G10_IconApplyDefaults(&sprite);
        sprite.x=0x80000;
        sprite.y=0x120000;
        sprite.a=1;
        SubHudSprite_Submit(&sprite,self[17]);
    }
}
