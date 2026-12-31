// FUN_overlay_21__0219dae0 - readable. matched: src/ov021/FUN_overlay_21__0219dae0.c
/* Coordinate boss slam animation slots, timing, and return to default AI state. */
#define OV_SELF_0219DAE0
#define OV_INT_020358E8
#include "psz_ov021.h"

enum { E0 = 0, E1 = 1 };

void BossOctoDiablo_State05SlamUpdate(unsigned char *self)
{
    BossOctoVec3 target;
    unsigned char *actor = OV_PTR_AT(unsigned char *, self, 4);
    void *owner = OV_VPTR_AT(self, 8);
    int aligned;
    if (OV_S32_AT(self, 0xc) == 1) {
        aligned = 0;
        if (BossOctoDiablo_AiQueryTargetPos(owner, &target)) aligned = BossOctoDiablo_TurnTowardTarget(actor, &target, 0x200, 1);
        if (OV_S32_AT(self, 0x10) == 30 || (aligned && OV021_COND_ENUM(OV_S32_AT(actor, 0xd8)) == 0)) {
            StageEvent_StartTrack(actor, 0, 10, 0x1000, 0);
            OV_S32_AT(self, 0xc) = 2;
            OV_S32_AT(self, 0x10) = 0;
        }
    }
    if (OV_S32_AT(self, 0xc) == 2 && OV_S32_AT(self, 0x10) == 15 && OV_S32_AT(actor, 0xe0) == 2) {
        StageActorTable_BindSlotAnim(actor, 0, 4, 0, 0x1000);
        StageActor_SetModelSlot(actor, 0, 4, 0);
        OV_S32_AT(self, 0x18) = 0;
    }
    if (OV_S32_AT(self, 0xc) == 4 && BossOctoDiablo_ReturnYawToZero(actor, 0x200)) StageStateMachine_QueueDefault(owner);
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        switch (OV_S32_AT(self, 0xc)) {
        case 0:
            StageEvent_StartTrack(actor, 0, 9, 0x1000, 0);
            OV_S32_AT(self, 0xc) = 1;
            break;
        case 2:
            if (OV_S32_AT(self, 0x18) > OV_S32_AT(self, 0x14)) {
                StageEvent_StartTrack(actor, 0, 9, 0x1000, 0);
                OV_S32_AT(self, 0xc) = 1;
                OV_S32_AT(self, 0x14) += 1;
            } else {
                StageEvent_StartTrack(actor, 0, 11, 0x1000, 0);
                OV_S32_AT(self, 0xc) = 3;
                if (OV_S32_AT(actor, 0xe0) == 2) StageActor_ResetModelAnim(actor, 0, 4);
            }
            break;
        case 3:
            StageEvent_StartTrack(actor, 0, 1, 0x1000, 0);
            OV_S32_AT(self, 0xc) = 4;
            break;
        }
        OV_S32_AT(self, 0x10) = 0;
    }
    OV_S32_AT(self, 0x10) += 1;
}
