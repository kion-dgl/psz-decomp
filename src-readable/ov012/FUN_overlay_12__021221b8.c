// FUN_overlay_12__021221b8 - readable. matched: src/ov012/FUN_overlay_12__021221b8.c
/* Process directional input and render the NPC party recruitment menu. */
#define OV_SELF_021221B8
#define OV012A_V_VEC16_ZERO_4
#define OV012A_V_G10_ICONAPPLYDEFAULTS_4
#define OV012A_V_SUBHUDSPRITE_SUBMIT_4
#include "psz_ov012_a.h"

void CityFacA_NpcMenuUpdate(void *self){
    int base=g_CityFacA_NpcPartyState[1];
    int count=base;
    CityFacA_Draw_021221B8 draw;
    if(g_CityFacA_NpcPartyState[2]>0) count=base+1;
    if(Pad_IsHeld(64) && count>0) CityFacA_NpcMenuStepUp(self,count-1);
    else if(Pad_IsHeld(128) && count>0) CityFacA_NpcMenuStepDown(self,count-1);
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    if((OV_PTR(signed char *, self))[4]>=base){
        draw.glyph=2;draw.x=0xb000;draw.y=0x8b000;
    }else{
        draw.glyph=1;draw.x=0xb000;draw.y=(unsigned)(OV_PTR(signed char *, self))[4]*0x12000+ 266240;
    }
    SubHudSprite_Submit(&draw,OV012A_DEREF_VPTR(self));
}
