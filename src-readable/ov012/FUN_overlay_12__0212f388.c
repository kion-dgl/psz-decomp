// FUN_overlay_12__0212f388 - readable. matched: src/ov012/FUN_overlay_12__0212f388.c
/* Render the Bestiary 3D preview bottom-screen frame, Wi-Fi icon, and stats. */
#define OV_SELF_0212F388
#include "psz_ov012_b.h"

void CityFacB_Bestiary_Draw3DMode(int *self){
    Draw draw;
    vec16_zero(&draw);G10_IconApplyDefaults(&draw);
    CityFacB_Bestiary_DrawHeaderFrame(self,1);CityFacB_CatalogUi_DrawWifiIcon();
    if(self[61]!=-1 && self[18]>0){
        draw.x=0x33000;draw.y=0xac000;draw.glyph=0;
        SubHudSprite_Submit(&draw,self[61]);
    }
    if(self[61]!=-1){
        draw.x=0;draw.y=0xac000;draw.glyph=1;
        SubHudSprite_Submit(&draw,self[61]);
    }
    CityFacB_Bestiary_DrawStatsAndList(self,1);
}
