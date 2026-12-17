// FUN_overlay_12__02136818 - readable. matched: src/ov012/FUN_overlay_12__02136818.c
/* Find a child facility dialog task by handle id and update its text and callbacks. */
#define OV_SELF_02136818
#include "psz_ov012_c.h"

void CityFacC_FacDialog_UpdateById(int handle, void *owner, const void *descriptor)
{
    void *cur_object=CityFacC_FacTask_FindChildById(handle,owner);
    if(cur_object)CityFacC_FacDialog_Configure(cur_object,descriptor);
}
