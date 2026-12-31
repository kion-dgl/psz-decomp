// FUN_overlay_12__0213366c - readable. matched: src/ov012/FUN_overlay_12__0213366c.c
/* Start the brief bounce animation timer for the up (0) or down (1) picker arrow. */
#define OV_SELF_0213366C
#include "psz_ov012_c.h"

void CityFacC_QtyPopup_TriggerArrowAnim(unsigned int *obj, int index)
{
    if(index>=0 && index<2) {
        (obj+index)[28]=3;
        obj[32]=15;
    }
}
