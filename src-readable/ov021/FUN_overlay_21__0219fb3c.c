// FUN_overlay_21__0219fb3c - readable. matched: src/ov021/FUN_overlay_21__0219fb3c.c
/* Carry and launch the captured player during Grab Throw B, then return to default state. */
#define OV_SELF_0219FB3C
#include "psz_ov021.h"

void BossOctoDiablo_State11GrabThrowBUpdate(void *self) {
    void *owner = OV_VPTR_AT(self, 8), *actor = OV_VPTR_AT(self, 4), *target, *effect;
    BossOctoVec3 position;
    short screen1[2], screen2[2];
    long long speed;
    int index, current_id;
    if (OV_S32_AT(self, 0xc) == 0) {
        target = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, OV_S32_AT(self, 0x1c)));
        if (target && PlayerActor_IsActive(target)) {
            if (OV_S32_AT(self, 0x24) == 20) {
                if (!BattlePartyActor_IsDead(target)) PlayerNetSync_SendGuardEnter(target);
                SubHud_CalcSpatialAudio(screen1, SubHud_GetGlobalContext(), &OV021_VEC_AT(self, 0x10), 0);
                StageAudio_PlayCue(26, 18, screen1[0], screen1[1], 4);
            } else if ((unsigned)OV_S32_AT(self, 0x24) >= 20 && (unsigned)OV_S32_AT(self, 0x24) < 30) {
                int x, z;
                index = (OV_U16_AT(actor, 0x44) >> 4) * 2;
                x = g_BossOctoDiablo_SinCosTable[index];
                z = g_BossOctoDiablo_SinCosTable[index + 1];
                speed = g_BossOctoDiablo_FxParam_021a1a18;
                OV_S32_AT(self, 0x10) += OV021_FX_MUL(x, speed);
                OV_S32_AT(self, 0x18) += OV021_FX_MUL(z, speed);
            } else if (OV_S32_AT(self, 0x24) == 30) {
                OV_S32_AT(self, 0x20) = FieldPropMgr_SpawnActor(actor, 13, 0, 0);
                position = OV021_VEC_AT(self, 0x10);
                position.y = 0;
                effect = HandleTable_ResolveObject(actor, OV_S32_AT(self, 0x20));
                if (effect) {
                    OV021_VEC_AT(effect, 0x5c) = position;
                    OV_S32_AT(effect, 0xe4) |= 0x4000;
                }
                SubHud_CalcSpatialAudio(screen2, SubHud_GetGlobalContext(), &OV021_VEC_AT(self, 0x10), 0);
                StageAudio_PlayCue(26, 19, screen2[0], screen2[1], 4);
            }
            PlayerActor_TeleportVec(target, &OV021_VEC_AT(self, 0x10));
        }
    }
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        switch (OV_S32_AT(self, 0xc)) {
        case 0:
            StageEvent_StartTrack(actor, 0, 4, 0x1000, 0);
            OV_S32_AT(self, 0xc) = 1;
            break;
        case 1:
            target = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, OV_S32_AT(self, 0x1c)));
            if (target) {
                if (!BattlePartyActor_IsDead(target)) PlayerNetSync_SendGuardExit(target);
                current_id = G10_LocalPlayerGetId();
                if (OV_S32_AT(self, 0x1c) == current_id)
                    OV021_CALL_VT_SLOT(g_BossOctoDiablo_FieldPropMgr, 46);
            }
            OV_S32_AT(owner, 0x80) = 1;
            StageStateMachine_QueueDefault(owner);
            break;
        }
        OV_S32_AT(self, 0x24) = 0;
    }
    ++OV_S32_AT(self, 0x24);
}
