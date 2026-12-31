// FUN_overlay_12__02131ad0 - readable. matched: src/ov012/FUN_overlay_12__02131ad0.c
/* Return the 2D resource handle for a facility sprite slot, or ~0u if uninitialized. */
#define OV_SELF_02131AD0
#include "psz_ov012_c.h"

unsigned int CityFacC_SpriteMgr_GetHandle(unsigned int index)
{
    Resource_02131ad0 *object=g_CityFacC_SpriteMgrInst;
    if(object) return object->handles[index];
    return ~0u;
}
