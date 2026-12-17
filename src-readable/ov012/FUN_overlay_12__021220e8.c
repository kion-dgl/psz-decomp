// FUN_overlay_12__021220e8 - readable. matched: src/ov012/FUN_overlay_12__021220e8.c
/* Submit NPC portrait, selection badge, and scroll indicator sprites. */
#define OV_SELF_021220E8
#define OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_4
#include "psz_ov012_a.h"

void CityFacA_NpcMenuDrawSprites(int *self)
{
    CityFacA_Draw_021220E8 first, other;
    int i;
    if (self[4]) {
        vec16_zero(&first);G10_IconApplyDefaults(&first);
        first.a=4;G8Minimap_CopyBasePos(&first.x,g_CityFacA_NpcSpritePositions);
        SubHudSprite_Submit(&first,CityFacA_SharedRes_GetHandle(7));
    } else {
        vec16_zero(&other);
        if (CityFacA_NpcMenuHandleToggle(self)) CityFacA_NpcMenuHandleRemove(self);
        NNS_G2dPushMtx();CityFacA_NpcMenuUpdate(self);
        for(i=0;i<4;i++) {
            if(g_CityFacA_NpcCandidateTable[i*2+1]==0) {
                other.a=3;other.x=0xb000;other.y=i*0x12000+ 266240;
                SubHudSprite_Submit(&other,self[0]);
            }
        }
        G10_IconApplyDefaults(&other);other.a=0;G8Minimap_CopyBasePos(&other.x,g_CityFacA_NpcArrowPositions);
        SubHudSprite_Submit(&other,self[0]);NNS_G2dPopMtx();
        if(self[3]) {self[3]=0;CityFacA_NpcMenuDrawRoster(self);}
    }
}
