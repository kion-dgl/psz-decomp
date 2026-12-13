// FUN_overlay_12__0213641c - readable. matched: src/ov012/FUN_overlay_12__0213641c.c
/* Dispatch reward delivery initialization (state 0) or popup wait (state 1). */
#define OV_SELF_0213641C
#include "psz_ov012_c.h"

int CityFacC_PassReward_Update(unsigned int *obj)
{
    switch(obj[0]) {
        case 0:
        CityFacC_PassReward_PrepareDelivery(obj);
        return 1;
        case 1:
        return CityFacC_PassReward_IsPopupBusy(obj);
        default:
        return 0;
    }
}
