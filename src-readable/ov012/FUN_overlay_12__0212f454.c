// FUN_overlay_12__0212f454 - readable. matched: src/ov012/FUN_overlay_12__0212f454.c
/* Detach, destroy, and unload the currently previewed 3D enemy model. */
#define OV_SELF_0212F454
#include "psz_ov012_b.h"

void CityFacB_Bestiary_UnloadActiveModel(int *self)
{
    int resource;
    int *child;

    if (self[66]) {
        resource = CityFac_Bestiary_GetModelResId(OV_VPTR(self[66]));
        G8BossObj_Detach(OV_VPTR(self[66]));
        child = OV_S32PTR(self[66]);
        if (child)
            OV012B_VCALL1_PTR(child);
        self[66] = 0;
        EnemyResourceCache_UnloadEnemy(g_Arm9_EnemyResCachePtr, resource);
    }
}
