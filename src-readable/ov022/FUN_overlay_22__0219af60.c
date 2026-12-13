// FUN_overlay_22__0219af60 - readable. matched: src/ov022/FUN_overlay_22__0219af60.c
/* Launch a bolt projectile from a model joint with randomized vertical elevation. */
#define OV_SELF_0219AF60
#include "psz_ov022.h"
#pragma opt_propagation off

void BossMech_SubEmitBoltFromJoint(unsigned char *self, int index, int id) {
    BossMechVec3 pos;
    BossMechVec3 vel;
    BossMechBoltDesc desc;
    unsigned short angle;
    int idx1, idx2, cos1;
    if (BossMech_SubGetJointPosYaw(self, index, &pos, &angle) == 1) {
        idx1 = ((int)(unsigned short)(FieldRand_Mod(0x444) + 728) >> 4) << 1;
        vel = g_ZeroVec3Const;
        idx2 = ((int)*OV_PTR(unsigned short *, (self + 42)) >> 4) << 1;
        cos1 = (int)((((long long)g_SinCosTable[idx1 + 1] << 12) + 2048) >> 12);
        vel.x = (int)(((long long)cos1 * g_SinCosTable[idx2] + 2048) >> 12);
        vel.y = -(int)((((long long)g_SinCosTable[idx1] << 12) + 2048) >> 12);
        vel.z = (int)(((long long)cos1 * g_SinCosTable[idx2 + 1] + 2048) >> 12);
        desc.kind = 2;
        desc.id = -1;
        vec3_set(&desc.pos, 0, 0, 0);
        vec3_set(&desc.vel, 0, 0, 0);
        desc.scale = 0;
        {
            const BossMechVec3 *pp = &pos;
            desc.kind = 0;
            desc.id = id;
            desc.pos = *pp;
            desc.vel = vel;
            desc.scale = 0x3000;
        }
        BossMech_BoltProjSpawn(*OV_PTR(void **, (self + 4)), &desc);
    }
}
