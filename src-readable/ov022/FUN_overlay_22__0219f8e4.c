// FUN_overlay_22__0219f8e4 - readable. matched: src/ov022/FUN_overlay_22__0219f8e4.c
/* Spawn the orb projectile's visual, launch, and trail effects plus its collider. */
#define OV_SELF_0219F8E4
#define OV022_ARM_MATH_CALLS
#include "psz_ov022.h"

void BossMech_OrbProjActivate(unsigned char *self,void *actor)
{
    BossMechVec3 direction,horizontal,scale;
    unsigned char *effect;
    int index;
    unsigned short yaw,pitch;
    if (actor==0) return;
    index=*(int *)(self+ 24);
    if (index<0 || index>=2) return;
    direction=*(const BossMechVec3 *)(self+ 44);
    {
        const BossMechVec3 *d = &direction;
        yaw = AT1_FX_Atan2Idx(d->x, d->z);
        horizontal.y = 0;
        horizontal.z = d->z;
        horizontal.x = d->x;
        pitch = (unsigned short)(0x10000 - AT1_FX_Atan2Idx(d->y, VecFx32_LengthV5(&horizontal)));
    }
    *(int *)(self+ 68)=FieldPropMgr_SpawnActor(actor,g_BossMech_OrbSpawnEffects[index].a,1,0);
    effect=HandleTable_ResolveObject(actor,*(int *)(self+ 68));
    if (effect) {
        *(BossMechVec3 *)(effect+ 92)=*(const BossMechVec3 *)(self+ 32);
        *OV_PTR(unsigned short *, (effect+ 106))=yaw;
        EffectNode_RefreshTransform(effect);
        *OV_PTR(unsigned short *, (effect+ 104))=pitch+ 49152;
        EffectNode_RefreshTransform(effect);
        *OV_PTR(unsigned int *, (effect+ 228))|=0x4000;
        StageAudio_PlayCueAtPos(actor,27,8,(const BossMechVec3 *)(self+8),1);
    }
    *(int *)(self+ 64)=FieldPropMgr_SpawnActor(actor,g_BossMech_OrbSpawnEffects[index].b,1,0);
    effect=HandleTable_ResolveObject(actor,*(int *)(self+ 64));
    if (effect) {
        scale.x=0x1000;scale.y=0x1000;scale.z=0;
        *(BossMechVec3 *)(effect+ 92)=*(const BossMechVec3 *)(self+ 32);
        *(BossMechVec3 *)(effect+ 80)=scale;
        *OV_PTR(unsigned short *, (effect+ 106))=yaw;
        EffectNode_RefreshTransform(effect);
        *OV_PTR(unsigned short *, (effect+ 104))=pitch;
        EffectNode_RefreshTransform(effect);
    }
    if (*(int *)(self+ 28)!=-1) {
        *(int *)(self+ 76)=EffectPool_AllocSlot(actor,*(int *)(self+ 28),0,0);
        ColliderPool_SetSlotPos(actor,*(int *)(self+ 76),(const BossMechVec3 *)(self+8));
    }
}
