// FUN_overlay_12__021363c4 - readable. matched: src/ov012/FUN_overlay_12__021363c4.c
/* Construct the password/mission reward handler and initialize its 4 reward slots. */
#define OV_SELF_021363C4
#include "psz_ov012_c.h"

void *CityFacC_PassReward_Ctor(unsigned int *obj)
{
    char *it, *end;
    obj[0] = 0;
    it = OV_CPTR(obj)+ 4;
    end = OV_CPTR(obj)+ 84;
    do {
        CityFacC_PassReward_ClearSlot(it);
        it += 20;
    } while (it < end);
    obj[21] = 0;
    obj[22] = 0;
    return obj;
}
