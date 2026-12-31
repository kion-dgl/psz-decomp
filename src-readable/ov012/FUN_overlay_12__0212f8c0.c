// FUN_overlay_12__0212f8c0 - readable. matched: src/ov012/FUN_overlay_12__0212f8c0.c
/* Allocate and construct the 3D stage state host used by the enemy viewer. */
#define OV_SELF_0212F8C0
#include "psz_ov012_c.h"

void *CityFacC_EnemyViewer_CreateStateHost(void)
{
    void *cur_object=psz_new(48);
    if(cur_object) return StageStateHost_CtorB(cur_object);
    return cur_object;
}
