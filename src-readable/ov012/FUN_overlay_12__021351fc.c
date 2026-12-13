// FUN_overlay_12__021351fc - readable. matched: src/ov012/FUN_overlay_12__021351fc.c
/* Draw the facility category emblem sprite corresponding to the current shop mode. */
#define OV_SELF_021351FC
#include "psz_ov012_c.h"

void CityFacC_ShopUi_DrawFacilityIcon(unsigned int state)
{
    struct D {
        unsigned short a,b,c,pad;
        int x,y;
    }
    d;
    int index;
    switch(state) {
        case 2:
        index=0;
        break;
        case 3:
        index=1;
        break;
        case 4:
        index=2;
        break;
        case 5:
        index=3;
        break;
        case 6:
        index=4;
        break;
        case 7:
        index=5;
        break;
        case 8:
        index=6;
        break;
        default:
        return;
    }
    vec16_zero(&d);
    G10_IconApplyDefaults(&d);
    d.a=index;
    G8Minimap_CopyBasePos(&d.x,OV_VPTR(((unsigned int)g_CityFacC_FacilityIconTable)));
    SubHudSprite_Submit(&d,CityFacC_SpriteMgr_GetHandle(6));
}
