// FUN_overlay_20__02198f90 - readable. matched: src/ov020/FUN_overlay_20__02198f90.c
/* Destroy the active spline path and reset spline travel distance to zero. */
#define OV_SELF_02198F90
#include "psz_ov020.h"

void BossReyburn_FlightClearSplinePath(void **actor_slots)
{
    void *spline_obj = OV_PTR(void **, actor_slots[53])[1];
    if (spline_obj) {
        if (spline_obj)
            OV020_VCALL_SLOT1(spline_obj);
        OV_PTR(void **, actor_slots[53])[1] = 0;
    }
    OV_PTR(unsigned int *, actor_slots[53])[2] = g_BossReyburn_ZeroFx;
}
