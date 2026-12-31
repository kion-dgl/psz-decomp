// FUN_overlay_20__02198794 - readable. matched: src/ov020/FUN_overlay_20__02198794.c
/* Destroy any active flight spline path and free the flight controller. */
#define OV_SELF_02198794
#include "psz_ov020.h"

void BossReyburn_FlightCtrlFree(void **actor_slots)
{
    if (actor_slots[53]) {
        void *spline_obj = OV_PTR(void **, actor_slots[53])[1];
        if (spline_obj) {
            if (spline_obj)
                OV020_VCALL_SLOT1(spline_obj);
            OV_PTR(void **, actor_slots[53])[1] = 0;
        }
        if (actor_slots[53]) {
            psz_delete(actor_slots[53]);
            actor_slots[53] = 0;
        }
    }
}
