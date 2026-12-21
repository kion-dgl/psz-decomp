// FUN_overlay_22__0219fa6c - readable. matched: src/ov022/FUN_overlay_22__0219fa6c.c
/* Advance orb projectile flight, ground impact explosion, and lifetime checks. */
#define OV_SELF_0219FA6C
#define OV022_ARM_MATH_CALLS
#include "psz_ov022.h"

void BossMech_OrbProjUpdate(void *self, void *owner)
{
    void *effect;
    BossMechVec3 scale, position;
    short screen[2];
    if (!owner) return;
    if (OV_S32_AT(self, 0x44) != -1) {
        if (++OV_S32_AT(self, 0x50) > OV_S32_AT(self, 0x38)) {
            FieldHandleTable_ReleaseEntry(owner, OV_S32_AT(self, 0x44));
            OV_S32_AT(self, 0x44) = -1;
        }
    }
    if (OV_S32_AT(self, 0x40) != -1) {
        effect = HandleTable_ResolveObject(owner, OV_S32_AT(self, 0x40));
        if (effect) {
            if (OV_S32_AT(self, 0x54) == 0) {
                G10_Vec3AddInPlace(&BOSSMECH_VEC3_AT(self, 8), &BOSSMECH_VEC3_AT(self, 0x2c));
                OV_S32_AT(self, 0x58) += VecFx32_LengthV5(&BOSSMECH_VEC3_AT(self, 0x2c));
            } else if (OV_S32_AT(self, 0x44) == -1) {
                OV_S32_AT(self, 0x58) -= VecFx32_LengthV5(&BOSSMECH_VEC3_AT(self, 0x2c));
                if (((OV_S32_AT(self, 0x58) <= g_ZeroFx32Const) ? BOSSMECH_E1 : BOSSMECH_E0)) OV_S32_AT(self, 4) = 1;
            }
            scale.x = 0x1000;
            scale.y = 0x1000;
            scale.z = OV_S32_AT(self, 0x58);
            BOSSMECH_VEC3_AT(effect, 0x50) = scale;
            BOSSMECH_VEC3_AT(effect, 0x5c) = BOSSMECH_VEC3_AT(self, 8);
            if (OV_S32_AT(self, 0xc) <= 0) OV_S32_AT(self, 0x54) = 1;
        }
    }
    if (OV_S32_AT(self, 0x54) == 1 && OV_S32_AT(self, 0x48) == -1 && OV_S32_AT(self, 0x18) >= 0 && OV_S32_AT(self, 0x18) < 2) {
        OV_S32_AT(self, 0x48) = FieldPropMgr_SpawnActor(owner, g_BossMech_OrbImpactEffects[OV_S32_AT(self, 0x18)].a, 1, 0);
        effect = HandleTable_ResolveObject(owner, OV_S32_AT(self, 0x48));
        if (effect) {
            position.x = OV_S32_AT(self, 8);
            position.y = 0;
            position.z = OV_S32_AT(self, 0x10);
            BOSSMECH_VEC3_AT(effect, 0x5c) = position;
            switch (OV_S32_AT(self, 0x18)) {
            case 0: OV_S32_AT(effect, 0xe4) |= 0x4000; break;
            case 1: OV_S32_AT(effect, 0xe4) |= 0x10000; break;
            }
        }
        SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), &BOSSMECH_VEC3_AT(self, 8), 1);
        StageAudio_PlayCue(2, 5, screen[0], screen[1], -1);
    }
    if (OV_S32_AT(self, 0x54) == 0) ColliderPool_SetSlotPos(owner, OV_S32_AT(self, 0x4c), &BOSSMECH_VEC3_AT(self, 8));
    if (!BossMech_OrbProjInArenaBounds(self)) OV_S32_AT(self, 4) = 1;
}
