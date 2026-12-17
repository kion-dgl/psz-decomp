// FUN_overlay_12__02130684 - readable. matched: src/ov012/FUN_overlay_12__02130684.c
/* Toggle the 3D item preview camera zoom target and start the interpolation timer. */
#define OV_SELF_02130684
#include "psz_ov012_c.h"

void CityFacC_ItemCatalog_ToggleCamZoom(unsigned int *obj)
{
    if(!obj[54]) {
        switch(obj[55]) {
            case 0:
            obj[55]=1;
            break;
            case 1:
            obj[55]=0;
            break;
            default:
            return;
        }
        obj[56]=0;
        obj[54]=1;
    }
}
