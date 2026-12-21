// FUN_overlay_12__02136808 - readable. matched: src/ov012/FUN_overlay_12__02136808.c
/* Find a child facility dialog task by handle id and invoke its virtual destructor. */
#define OV_SELF_02136808
#include "psz_ov012_c.h"

void CityFacC_FacDialog_DestroyById(int handle, void *owner)
{
    void *cur_object=CityFacC_FacTask_FindChildById(handle,owner);
    if(cur_object)CityFacC_FacTask_InvokeDestroy(cur_object);
}
