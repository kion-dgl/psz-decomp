// FUN_overlay_19__0219c158 - readable. matched: src/ov019/FUN_overlay_19__0219c158.c
/* Spawn a cast-burst visual effect at Dark Falz joint 14. */
#define OV_SELF_0219C158
#include "psz_ov019.h"

typedef struct BossDarkFalzBurstFrame {
    BossDarkFalzVec3 copy_pos;
    BossDarkFalzVec3 local_origin;
    int joint_rot[9];
    int joint_mtx[12];
    BossDarkFalzVec3 world_pos;
} BossDarkFalzBurstFrame;

void BossDarkFalz_OrbMeteorSpawnBurstFx(int *state)
{
    BossDarkFalzBurstFrame frame;
    void *actor = OV_VPTR(state[1]);
    void *model;

    frame.world_pos.x = 0;
    frame.world_pos.y = 0;
    frame.world_pos.z = 0;
    model = G9Actor_GetModelSlot(actor, 0);
    if (model && G10_ModelGetJointTransform(model, 14, frame.joint_mtx, frame.joint_rot)) {
        FbMem_ZeroBytes(&frame.local_origin, 12);
        NITRO_V4_MtxMultVec43(&frame.local_origin, frame.joint_mtx, &frame.local_origin);
        vec3_copy(&frame.copy_pos, &frame.local_origin);
        frame.world_pos = frame.copy_pos;
        if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
            void *burst_fx = psz_new(52);
            if (burst_fx)
                burst_fx = BossDarkFalz_BurstFxCtor(burst_fx, &frame.world_pos);
            BossDarkFalz_AddSubObj(actor, burst_fx);
        }
    }
}
