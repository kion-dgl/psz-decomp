// FUN_overlay_20__02199084 - readable. matched: src/ov020/FUN_overlay_20__02199084.c
/* Destroy any active spline path and reset all flight controller state fields. */
#define OV_SELF_02199084
#include "psz_ov020.h"

void BossReyburn_FlightResetState(void **actor_slots)
{
    void *spline_obj = OV_PTR(void **, actor_slots[53])[1];
    if (spline_obj) {
        if (spline_obj)
            OV020_VCALL_SLOT1(spline_obj);
        OV_PTR(void **, actor_slots[53])[1] = 0;
    }
    BossReyburn_FlightCtrlReset(actor_slots[53]);
}
