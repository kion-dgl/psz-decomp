// FUN_overlay_19__0219c838 - readable. matched: src/ov019/FUN_overlay_19__0219c838.c
/* Update Dark Falz's mega-beam state through target tracking, charging, firing the sweeping beam, and recovery. */
#define OV_SELF_0219C838
#include "psz_ov019.h"

void BossDarkFalz_MegaBeamStateUpdate(unsigned char *state)
{
    BossDarkFalzVec3 aim_dir, sfx_pos, target_pos;
    unsigned char *actor = OV_PTR_AT(unsigned char *, state, 4);
    unsigned char *ai_ctrl = OV_PTR_AT(unsigned char *, state, 8);
    unsigned char *target_player;

    if (StageEvent_IsTrackComplete(actor, 0)) {
        OV_U32_AT(state, 0xc) += 1;
        switch (OV_U32_AT(state, 0xc)) {
        case 4:
            StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 12, DF_FX_ONE, 0);
            break;
        case 5:
            BossDarkFalz_MegaBeamSpawnCharge(state);
            break;
        case 9:
            if (OV_S32_AT(state, 0x10) == 1)
                StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 14, DF_FX_ONE, 0);
            else
                StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 13, DF_FX_ONE, 0);
            break;
        case 10:
            OV_S32_AT(actor, 0x180) = 0;
            StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 15, DF_FX_ONE, 0);
            break;
        case 11:
            StageEvent_StartTrack(OV_VPTR_AT(state, 4), 0, 16, DF_FX_ONE, 0);
            break;
        case 12:
            StageStateMachine_QueueDefault(OV_VPTR_AT(state, 8));
            break;
        }
    }
    if (OV_U32_AT(state, 0xc) > 12)
        StageStateMachine_QueueDefault(OV_VPTR_AT(state, 8));
    if (BossDarkFalz_ConsumeLaserFireFlag(actor) == 1)
        BossDarkFalz_MegaBeamFireLaser(state);
    if (OV_U32_AT(state, 0xc) < 5) {
        aim_dir.x = 0;
        aim_dir.y = 0;
        aim_dir.z = -DF_FX_ONE;
        target_player = OV_U8PTR(ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossDarkFalz_FieldActorMgr, OV_S32_AT(ai_ctrl, 0x68))));
        if (target_player && G8Actor_IsReadyForWarp(target_player)) {
            const BossDarkFalzVec3 *player_pos = OV_OFF_T(const BossDarkFalzVec3, target_player, 0x9c);
            target_pos.x = player_pos->x;
            target_pos.y = player_pos->y;
            target_pos.z = player_pos->z;
            aim_dir = target_pos;
        }
        BossDarkFalz_TurnTowardDir(actor, &aim_dir);
    }
    if (BossDarkFalz_HasAudioTriggerFlag(actor) == 1) {
        sfx_pos = OV_PTR_AT(const BossDarkFalzVec3, actor, 0x38);
        StageAudio_PlaySfxAtPos(actor, 29, 2, &sfx_pos, 1);
    }
}
