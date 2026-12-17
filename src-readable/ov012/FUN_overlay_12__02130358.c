// FUN_overlay_12__02130358 - readable. matched: src/ov012/FUN_overlay_12__02130358.c
/* Switch between the 2D info panel and 3D model inspection view for the selected item. */
#define OV_SELF_02130358
#include "psz_ov012_c.h"

int CityFacC_ItemCatalog_OnToggleView(int *obj)
{
    if(obj[16]!=1)return 0;
    if(obj[17]==1) {
        CityFacC_FacTask_StartFadeOut(obj,0);
        obj[16]=obj[18]==0?2:3;
        return 1;
    }
    return 0;
}
