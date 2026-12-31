// FUN_overlay_19__0219c094 - readable. matched: src/ov019/FUN_overlay_19__0219c094.c
/* Spawn a 12-projectile ring of arcing meteors outward from Dark Falz joint 14. */
#define OV_SELF_0219C094
#include "psz_ov019.h"

void BossDarkFalz_OrbMeteorSpawnMeteors(int *state)
{
    BossDarkFalzVec3 origin_pos;
    int joint_mtx[12], joint_rot[9];
    BossDarkFalzVec3 zero_vec, rot_off, copy_pos, unit_off, spawn_pos;
    int *actor = OV_PTR(int *, state[1]);
    void *model;

    origin_pos.x = 0;
    origin_pos.y = 0;
    origin_pos.z = 0;
    model = G9Actor_GetModelSlot(actor, 0);
    if (model && G10_ModelGetJointTransform(model, 14, joint_mtx, joint_rot)) {
        unsigned short base_yaw;
        int volley_idx;

        FbMem_ZeroBytes(&zero_vec, 12);
        NITRO_V4_MtxMultVec43(&zero_vec, joint_mtx, &zero_vec);
        vec3_copy(&copy_pos, &zero_vec);
        origin_pos = copy_pos;
        base_yaw = OV_U16_AT(actor, 0x44);
        for (volley_idx = 0; volley_idx < DF_METEOR_VOLLEY_COUNT; volley_idx++) {
            if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
                void *meteor;
                unsigned short launch_yaw;

                unit_off.x = 0;
                unit_off.y = 0;
                unit_off.z = DF_FX_HALF;
                rot_off = unit_off;
                launch_yaw = OV_U16(base_yaw + (volley_idx << 16) / DF_METEOR_VOLLEY_COUNT);
                Math_RotateVecY(&rot_off, launch_yaw);
                meteor = psz_new(76);
                if (meteor) {
                    G10_Vec3Add(&spawn_pos, &origin_pos, &rot_off);
                    meteor = BossDarkFalz_MeteorCtor(meteor, &spawn_pos, launch_yaw, volley_idx);
                }
                BossDarkFalz_AddSubObj(actor, meteor);
            }
        }
    }
}
