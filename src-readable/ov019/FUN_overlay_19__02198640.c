// FUN_overlay_19__02198640 - readable. matched: src/ov019/FUN_overlay_19__02198640.c
/* Tick all active Dark Falz sub-objects, remove finished ones, and advance the orbit oscillation speed. */
#define OV_SELF_02198640
#include "psz_ov019.h"

void BossDarkFalz_UpdateSubObjs(BossDarkFalzActor *actor)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        char *sub_obj = OV_CPTR(actor->sub_objects[slot_idx]);
        if (sub_obj) {
            DF_VCALL_OWNER(sub_obj, 3, actor);
            sub_obj = OV_CPTR(actor->sub_objects[slot_idx]);
            if (OV_S32_AT(sub_obj, 0x1c) == 1)
                BossDarkFalz_RemoveSubObjByHandle(actor, OV_S32_AT(sub_obj, 4));
        }
    }
    actor->orbit_phase_angle += (BossDarkFalz_IsOrbSpinFastCommand(actor) == 1 ? 8 : 1) << 8;
    if (actor->orbit_phase_angle == DF_YAW_HALF_TURN)
        actor->orbit_amp = StageActor_RandRange(actor, 3) << 10;
    actor->orbit_speed_scale = OV_S32((OV_S64(actor->orbit_amp) *
        (OV_S32(g_BossDarkFalz_SinCosTable[(OV_S32(actor->orbit_phase_angle) >> 4) * 2 + 1]) + DF_FX_ONE) + DF_FX_HALF) >> 12) + DF_FX_ONE;
}
