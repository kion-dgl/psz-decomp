// FUN_overlay_12__021334bc - readable. matched: src/ov012/FUN_overlay_12__021334bc.c
/* Render the quantity picker frame, decimal digits, unit icon, and arrow markers. */
#define OV_SELF_021334BC
#include "psz_ov012_c.h"

void CityFacC_QtyPopup_Render(int *self)
{
    D sprite;
    int digits[10], val,i,handle;
    unsigned short icon_cursor,icon_unit;
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    val=self[23];
    for(i=0;i<10;i++) {
        digits[i]=val%10;
        val/=10;
    }
    switch(self[26]) {
        case 1:
        icon_cursor=18;
        icon_unit=10;
        break;
        case 0:
        icon_cursor=23;
        icon_unit=15;
        break;
        default:
        return;
    }
    handle=CityFacC_SpriteMgr_GetHandle(1);
    sprite.y=(self[17]+15)<<12;
    sprite.x=(self[16]+36+4*self[25])<<12;
    for(i=0;i<self[25];i++) {
        sprite.a=digits[i]+8;
        SubHudSprite_Submit(&sprite,handle);
        if(self[24]!=i) {
            sprite.a=icon_cursor;
            SubHudSprite_Submit(&sprite,self[27]);
        }
        sprite.x-=8<<12;
    }
    CityFacC_QtyPopup_DrawArrows(self);
    sprite.x=self[16]<<12;
    sprite.y=self[17]<<12;
    sprite.a=icon_unit;
    SubHudSprite_Submit(&sprite,self[27]);
}
