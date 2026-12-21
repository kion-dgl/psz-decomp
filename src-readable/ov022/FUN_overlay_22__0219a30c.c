// FUN_overlay_22__0219a30c - readable. matched: src/ov022/FUN_overlay_22__0219a30c.c
/* Step this sub-actor's yaw toward a target player using a linear angle step. */
#define OV_SELF_0219A30C
#include "psz_ov022.h"

void BossMech_SubTurnStepToPlayer(unsigned char *p,int index,unsigned int step)
{
    BossMechVec3 position=g_ZeroVec3Const;
    unsigned char *target=BossMech_FindActivePlayer(index,0);
    if(target) {
        BossMechVec3 v;
        vec3_copy(&v,target+180);
        position=v;
    }
    Vec3U32_SubAssign(&position,(const BossMechVec3 *)(p+16));
    *OV_PTR(unsigned short *, (p+42))=BossMech_AngleStepToward(*OV_PTR(unsigned short *, (p+42)),AT1_FX_Atan2Idx(position.x,position.z),step);
}
