// FUN_overlay_22__02199948 - readable. matched: src/ov022/FUN_overlay_22__02199948.c
/* Drive the Humilias homing rush attack, steering, collider tracking, and impacts. */
#define OV_SELF_02199948
#define OV022_ARM_MATH_CALLS
#include "psz_ov022.h"

void BossMech_CoreStateRushUpdate(void *self) {
    int state = BossMech_SubGetAnimId(self), length, remaining, scale, rounded, reciprocal, handle;
    unsigned bits;
    unsigned short angle, angle2;
    BossMechVec3 direction, movement, position, targetpos;
    void *target;

    switch (state) {
    case 35:
        if (BossMech_SubIsAnimEnding(self)) BossMech_CoreSyncRootAndAnim(self, 36);
        if (OV_S32_AT(self, 0x48) == 60) {
            StageActorTable_BindSlotAnim(OV_VPTR_AT(self, 4), OV_S32_AT(OV_VPTR_AT(self, 0xc), 0), 4, 0, 0);
            StageActor_SetModelSlot(OV_VPTR_AT(self, 4), OV_S32_AT(OV_VPTR_AT(self, 0xc), 0), 4, 0x3c000);
        }
        break;
    case 36:
        direction = g_ZeroVec3Const;
        target = BossMech_FindActivePlayer(OV_S8_AT(self, 0x14d), 1);
        if (target) {
            direction.x = OV_S32_AT(target, 0xb4) - OV_S32_AT(self, 0x10);
            direction.z = OV_S32_AT(target, 0xbc) - OV_S32_AT(self, 0x18);
        }
        length = VecFx32_LengthV5(&direction);
        if (length <= 41) {
            direction.z = 0x1000;
            length = VecFx32_LengthV5(&direction);
        }
        movement = direction;
        G8Vec3_NormalizeInPlace(&movement);
        scale = length - 0x5000;
        CurveSpline_ScaleVec3InPlace(&movement, &scale);
        remaining = 72 - OV_S32_AT(self, 0x48);
        if (remaining < 1) remaining = 1;
        if (remaining > 0) bits = SoftFloat_Mul(0x3f000000, SoftFloat_FromInt((int)((unsigned)remaining << 12)));
        else bits = SoftFloat_Div(SoftFloat_FromInt((int)((unsigned)remaining << 12)), 0x3f000000);
        rounded = SoftFloat_ToInt(bits);
        Fx32_InvPtr(&reciprocal, &rounded);
        CurveSpline_ScaleVec3InPlace(&movement, &reciprocal);
        OV_S32_AT(self, 0x10) += movement.x;
        OV_S32_AT(self, 0x14) += movement.y;
        OV_S32_AT(self, 0x18) += movement.z;
        angle = AT1_FX_Atan2Idx(direction.x, direction.z);
        OV_U16_AT(self, 0x2a) = BossMech_AngleStepToward(OV_U16_AT(self, 0x2a), angle, 0x888);
        BossMech_SubPlaySfxSelf(self, 16);
        if (OV_S32_AT(self, 0x48) >= 71) {
            position = g_ZeroVec3Const;
            BossMech_SubGetJointPosYaw(self, 0, &position, &angle2);
            handle = BossMech_SubSpawnEffect(self, 12, 0, &position);
            BossMech_SubSetEffectYaw(self, handle, OV_U16_AT(self, 0x2a));
            BossMech_SubPlayCueSelf(self, 17);
            BossMech_SubPlayAnim(self, 37);
        }
        break;
    case 37:
        if (BossMech_SubIsAnimFrame(self, 0x8000) == 1) {
            target = BossMech_FindActivePlayer(OV_S8_AT(self, 0x14d), 1);
            if (target) {
                vec3_set(&targetpos, OV_S32_AT(target, 0xb4), OV_S32_AT(target, 0xb8), OV_S32_AT(target, 0xbc));
                handle = BossMech_SubSpawnEffect(self, 26, 0, &targetpos);
                BossMech_SubSetEffectBit(self, handle, 16, 1);
            }
            if (BossMech_SubAllocCollider(self, 11, 0) == 1) BossMech_SubSetColliderXZ(self, OV_S32_AT(self, 0x10), OV_S32_AT(self, 0x18));
        }
        if (BossMech_SubIsAnimEnding(self)) {
            BossMech_SubReleaseCollider(self);
            BossMech_CoreSyncRootAndAnim(self, 38);
            StageActorTable_BindSlotAnim(OV_VPTR_AT(self, 4), OV_S32_AT(OV_VPTR_AT(self, 0xc), 0), 4, 1, 0x1000);
        }
        break;
    case 38:
        if (OV_S32_AT(self, 0x48) == 109) StageActor_ResetModelAnim(OV_VPTR_AT(self, 4), OV_S32_AT(OV_VPTR_AT(self, 0xc), 0), 4);
        break;
    }
    BossMech_SubSetTransform(self, &BOSSMECH_VEC3_AT(self, 0x10), OV_U16_AT(self, 0x28), OV_U16_AT(self, 0x2a), OV_U16_AT(self, 0x2c));
    switch (state) {
    case 35:
    case 36:
    case 37:
    case 38:
        break;
    default:
        BossMech_CoreDecideAfterRush(self);
        break;
    }
}
