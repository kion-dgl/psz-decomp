// FUN_overlay_19__0219854c - readable. matched: src/ov019/FUN_overlay_19__0219854c.c
/* Find the ready perimeter crystal whose angular heading best aligns with the queried yaw. */
#define OV_SELF_0219854C
#include "psz_ov019.h"

void *BossDarkFalz_FindNearestCrystalToYaw(BossDarkFalzActor *actor, unsigned int yaw_angle)
{
    BossDarkFalzVec3 query_dir, cand_dir, unit_z;
    void *best_crystal;
    int best_dot, slot_idx;

    unit_z.x = 0;
    unit_z.y = 0;
    unit_z.z = DF_FX_ONE;
    query_dir = unit_z;
    Math_RotateVecY(&query_dir, yaw_angle);
    best_crystal = 0;
    best_dot = -DF_FX_ONE;
    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        int *sub_obj = OV_PTR(int *, actor->sub_objects[slot_idx]);
        if (sub_obj && sub_obj[2] == DF_SUBOBJ_CAT_CRYSTAL && DF_VCALL_PRED(sub_obj, 6)) {
            unsigned int crystal_yaw = OV_PTR(unsigned short *, actor->sub_objects[slot_idx])[12];
            BossDarkFalzVec3 cand_unit;
            int dot_val;

            cand_unit.x = 0;
            cand_unit.y = 0;
            cand_unit.z = DF_FX_ONE;
            cand_dir = cand_unit;
            Math_RotateVecY(&cand_dir, crystal_yaw);
            dot_val = Arm_VecDotV5(&query_dir, &cand_dir);
            if (DF_BOOL_ENUM(dot_val > best_dot)) {
                best_dot = dot_val;
                best_crystal = actor->sub_objects[slot_idx];
            }
        }
    }
    return best_crystal;
}
