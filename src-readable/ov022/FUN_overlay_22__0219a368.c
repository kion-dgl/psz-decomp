// FUN_overlay_22__0219a368 - readable. matched: src/ov022/FUN_overlay_22__0219a368.c
/* Interpolate this sub-actor's yaw toward a target player by an fx32 blend factor. */
#define OV_SELF_0219A368
#include "psz_ov022.h"

void BossMech_SubTurnLerpToPlayer(unsigned char *p,int index,unsigned int step)
{
    BossMechVec3 position=g_ZeroVec3Const;
    unsigned char *target=BossMech_FindActivePlayer(index,0);
    if(target) {
        BossMechVec3 v;
        vec3_copy(&v,target+180);
        position=v;
    }
    Vec3U32_SubAssign(&position,(const BossMechVec3 *)(p+16));
    *OV_PTR(unsigned short *, (p+42))=BossMech_AngleLerpFx(*OV_PTR(unsigned short *, (p+42)),AT1_FX_Atan2Idx(position.x,position.z),step);
}
