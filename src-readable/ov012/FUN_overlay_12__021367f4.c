// FUN_overlay_12__021367f4 - readable. matched: src/ov012/FUN_overlay_12__021367f4.c
/* Return whether a child facility dialog task with the given handle id exists. */
#define OV_SELF_021367F4
#include "psz_ov012_c.h"

int CityFacC_FacDialog_Exists(unsigned int key, void *owner)
{
    return CityFacC_FacTask_FindChildById(key,owner)!=0;
}
