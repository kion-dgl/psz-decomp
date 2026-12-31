// FUN_overlay_12__0212f2c4 - readable. matched: src/ov012/FUN_overlay_12__0212f2c4.c
/* Render the Bestiary 2D list header, preview card, scrollbar, and stats. */
#define OV_SELF_0212F2C4
#include "psz_ov012_b.h"

void CityFacB_Bestiary_DrawListMode(unsigned char *self) {
    D sprite;
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    CityFac_GfxBank_SyncReady();
    CityFacB_Bestiary_DrawHeaderFrame(self,0);
    if(*OV_S32PTR((self+ 244))!=-1&&*OV_S32PTR((self+ 72))>0) {
        sprite.x=0x33<<12;
        sprite.y=0x5b<<14;
        sprite.a=3;
        SubHudSprite_Submit(&sprite,*OV_S32PTR((self+ 244)));
    }
    CityFacB_Bestiary_DrawStatsAndList(self,0);
    if(*OV_S32PTR((self+ 72))>0) {
        if(*OV_S32PTR((self+ 244))!=-1) {
            sprite.x=2<<18;
            sprite.y=0x12<<16;
            sprite.a=0;
            SubHudSprite_Submit(&sprite,*OV_S32PTR((self+ 244)));
        }
        if(*OV_S32PTR((self+ 252))) {
            const void *text;
            CityFacB_TextMgr_ClearSub();
            *OV_S32PTR((self+ 252))=0;
            text=CityFacB_CatalogMgr_LookupMsg(4,*OV_S16PTR((self+ 80+2*(*OV_S32PTR((self+ 236))))));
            CityFacB_TextMgr_DrawSubControlStr(text,13,119,2);
        }
    }
}
