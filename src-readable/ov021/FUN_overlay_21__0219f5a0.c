// FUN_overlay_21__0219f5a0 - readable. matched: src/ov021/FUN_overlay_21__0219f5a0.c
/* Update the held player's position with the boss joint and check release or throw timing. */
#define OV_SELF_0219F5A0
#define OV_ARM_0205C8CC
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State09GrabHoldUpdate(void *self) {
    BossOctoVec3 pos1;
    BossOctoVec3 delta;
    BossOctoVec3 pos2;
    int xoriginal;
    int force;
    short screen[2];
    int scaled;
    int absoriginal;
    int absforce;
    void *part = OV_VPTR_AT(self, 8);
    void *owner = OV_VPTR_AT(self, 4);
    void *actor = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, OV_S32_AT(self, 0x1c)));

    if (actor) {
        switch (OV_S32_AT(self, 0xc)) {
        case 0: {
            pos1 = OV021_VEC_AT(owner, 0x38);
            int dz = pos1.z - OV_S32_AT(self, 0x18);
            int dy = pos1.y - OV_S32_AT(self, 0x14);
            int dx = pos1.x - OV_S32_AT(self, 0x10);
            delta.x = dx;
            delta.y = dy;
            OV021_VOL_VEC_Y(delta) = 0;
            OV021_VOL_VEC_Z(delta) = dz;
            int distance = OV021_FX_MUL(delta.z, delta.z) + (OV021_FX_MUL(delta.x, delta.x) + OV021_FX_MUL(delta.y, delta.y));
            if ((distance < OV_S32_AT(g_BossOctoDiablo_FxTable_021a199c, 0)) ? 1 : 0) {
                OV021_VEC_AT(self, 0x10) = pos1;
                StageEvent_StartTrack(owner, 0, 5, 4096, 0);
                OV_S32_AT(self, 0xc) = 1;
                OV_S32_AT(self, 0x20) = 0;
            } else {
                xoriginal = dx;
                if (delta.x || delta.w[1] || delta.w[2])
                    StageVec3_NormalizeHw(&delta, &delta);
                int speed = OV_S32_AT(g_BossOctoDiablo_FxTable_021a199c, 0xc);
                delta.x = OV021_FX_MUL(delta.x, speed);
                delta.y = OV021_FX_MUL(delta.y, speed);
                delta.z = OV021_FX_MUL(delta.z, speed);
                scaled = delta.x;
                Fx32_MulToDst(&force, &scaled, &g_BossOctoDiablo_FxParam_021a19a4);
                Fx32_AbsToDst(&absforce, &force);
                Fx32_AbsToDst(&absoriginal, &xoriginal);
                if (OV_BOOL_TEST(absoriginal > absforce))
                    delta.x = force;
                OV_S32_AT(self, 0x10) += delta.x;
                OV_S32_AT(self, 0x14) += delta.y;
                OV_S32_AT(self, 0x18) += delta.z;
            }
            break;
        }
        case 2:
            if (OV_U32_AT(self, 0x20) % 30 == 15 && OV_S32_AT(self, 0x1c) == G10_LocalPlayerGetId() && !BattlePartyActor_IsDead(actor)) {
                PlayerEvent_Send(OV_S32_AT(owner, 0xc), 13, OV_S32_AT(self, 0x1c), 0, 0);
                pos2 = OV021_VEC_AT(owner, 0x38);
                SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), &pos2, 0);
                StageAudio_PlayCue(0x1a, 15, screen[0], screen[1], 4);
            }
            break;
        }
        PlayerActor_TeleportVec(actor, &OV021_VEC_AT(self, 0x10));
    } else {
        OV_S32_AT(part, 0x80) = 10;
        StageStateMachine_QueueDefault(part);
    }

    if (StageEvent_IsTrackEmpty(owner, 0)) {
        if (OV_S32_AT(self, 0xc) == 1) {
            StageEvent_StartTrack(owner, 0, 6, 4096, 0);
            OV_S32_AT(self, 0xc) = 2;
        }
        OV_S32_AT(self, 0x20) = 0;
    } else if (OV_S32_AT(self, 0xc) == 2) {
        int reason = 0;
        if (OV_U32_AT(self, 0x20) > 150 || OV_S32_AT(part, 0xf4))
            reason = 10;
        else if (OV_S16_AT(owner, 0x18) / 20 < OV_S32_AT(part, 0xa4))
            reason = 9;
        if (reason) {
            actor = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, OV_S32_AT(self, 0x1c)));
            if (actor && PlayerActor_IsActive(actor))
                OV_S32_AT(actor, 0xf8) |= 2;
            OV_S32_AT(part, 0x80) = reason;
            StageStateMachine_QueueDefault(part);
        }
    }
    OV_S32_AT(self, 0x20)++;
}
#ifdef __cplusplus
}
#endif
