// FUN_overlay_12__02135270 - readable. matched: src/ov012/FUN_overlay_12__02135270.c
/* Map a shop kind identifier (0..6) to its message table group index (0..5). */
#define OV_SELF_02135270
#include "psz_ov012_c.h"

int CityFacC_ShopUi_MapKindToMsgGroup(unsigned int selector)
{
    switch(selector) {
        case 0:
        case 1:
        case 2:
        return 0;
        case 3:
        return 1;
        case 4:
        return 2;
        case 5:
        return 4;
        case 6:
        return 5;
        default:
        return -1;
    }
}
