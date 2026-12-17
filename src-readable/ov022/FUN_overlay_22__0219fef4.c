// FUN_overlay_22__0219fef4 - readable. matched: src/ov022/FUN_overlay_22__0219fef4.c
/* Advance bolt projectile flight, ground impact, trail lifetime, and bounds checks. */
#define OV_SELF_0219FEF4
#define OV022_ARM_MATH_CALLS
#include "psz_ov022.h"

void BossMech_BoltProjUpdate(void *self, void *owner)
{
    void *effect;
    BossMechVec3 scale, position;
    short screen[2];
    int *limit;
    if (!owner) return;
    G10_Vec3AddInPlace(&BOSSMECH_VEC3_AT(self, 8), &BOSSMECH_VEC3_AT(self, 0x2c));
    if (OV_S32_AT(self, 0x40) != -1) {
        ++OV_S32_AT(self, 0x50);
        if (OV_S32_AT(self, 0x50) > 1) { FieldHandleTable_ReleaseEntry(owner, OV_S32_AT(self, 0x40)); OV_S32_AT(self, 0x40) = -1; }
    }
    if (OV_S32_AT(self, 0x3c) != -1) {
        effect = HandleTable_ResolveObject(owner, OV_S32_AT(self, 0x3c));
        if (effect) {
            if (((OV_S32_AT(self, 0x5c) != OV_S32_AT(self, 0x38)) ? BOSSMECH_E1 : BOSSMECH_E0)) {
                OV_S32_AT(self, 0x5c) += VecFx32_LengthV5(&BOSSMECH_VEC3_AT(self, 0x2c));
                limit = (((OV_S32_AT(self, 0x5c) < OV_S32_AT(self, 0x38)) ? BOSSMECH_E1 : BOSSMECH_E0) != 0) ? &OV_S32_AT(self, 0x5c) : &OV_S32_AT(self, 0x38);
                OV_S32_AT(self, 0x5c) = *limit;
            }
            scale.x = 0x1000; scale.y = 0x1000; scale.z = OV_S32_AT(self, 0x5c);
            BOSSMECH_VEC3_AT(effect, 0x50) = scale;
            BOSSMECH_VEC3_AT(effect, 0x5c) = BOSSMECH_VEC3_AT(self, 8);
            if (OV_S32_AT(self, 0xc) <= 0) OV_S32_AT(self, 0x58) = 1;
        }
    }
    if (OV_S32_AT(self, 0x58) == 1) {
        ++OV_S32_AT(self, 0x54);
        if (OV_S32_AT(self, 0x44) == -1 && OV_S32_AT(self, 0x18) >= 0 && OV_S32_AT(self, 0x18) < 2) {
            OV_S32_AT(self, 0x44) = FieldPropMgr_SpawnActor(owner, g_BossMech_BoltImpactEffects[OV_S32_AT(self, 0x18)].a, 1, 0);
            effect = HandleTable_ResolveObject(owner, OV_S32_AT(self, 0x44));
            if (effect) {
                position.x = OV_S32_AT(self, 8); position.y = 0; position.z = OV_S32_AT(self, 0x10);
                BOSSMECH_VEC3_AT(effect, 0x5c) = position;
                OV_S32_AT(effect, 0xe4) |= 0x4000;
            }
            SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), &BOSSMECH_VEC3_AT(self, 8), 1);
            StageAudio_PlayCue(2, 5, screen[0], screen[1], -1);
        }
    }
    if (OV_S32_AT(self, 0x58) == 0) ColliderPool_SetSlotPos(owner, OV_S32_AT(self, 0x48), &BOSSMECH_VEC3_AT(self, 8));
    if (!BossMech_BoltProjIsAlive(self)) OV_S32_AT(self, 4) = 1;
}
