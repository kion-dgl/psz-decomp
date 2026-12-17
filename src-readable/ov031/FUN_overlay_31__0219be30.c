// FUN_overlay_31__0219be30 - readable. matched: src/ov031/FUN_overlay_31__0219be30.c
/* Update Mother Core AI: monitor blade count for phase-2 rage, broadcast cmds, switch states. */
#define OV_SELF_0219BE30
#include "psz_ov031.h"

void BossMother_CoreAiUpdate(BossMotherCoreAi *ai)
{
    BossMotherCoreActor *core = OV_PTR(BossMotherCoreActor *, ai->actor);
    int flag = !!(core->phase_flags & 2);

    if (flag == 0) {
        int blade_cnt = ActionEntryPool_CountByKey(OV031_ACTION_POOL(), 1);
        if (blade_cnt < ai->blade_count) {
            ai->blade_count = blade_cnt;
            if (blade_cnt <= 1 && (flag = !!(core->phase_flags & 1)) == 0)
                ai->pending_cmd = 4;
            else
                ai->pending_cmd = 3;
        }
        ai->blade_count = blade_cnt;
    }

    if (GameConfig_IsLocalPlayerContext(&g_BossMother_GameConfig) == 1 && OV031_BOOL_NEZ(ai->pending_cmd)) {
        if (ai->pending_cmd == 8) {
            unsigned long long *prng = g_BossMother_PrngState;
            unsigned long long acc = prng[2] + crt_mul64(prng[1], prng[0]);
            prng[0] = acc;
            ai->repeat_count = OV_S32(crt_mul64(acc >> 32, 3) >> 32) + 2;
            ai->aim_yaw = BossMother_CoreCalcClampedYaw(core);
        } else {
            ai->repeat_count = 0;
            ai->aim_yaw = 0;
        }
        BossMother_CoreSendNetCmd(core, ai->pending_cmd, ai->repeat_count, ai->aim_yaw);
        ai->pending_cmd = 0;
    }

    flag = !(ai->current_state != ai->default_state);
    if (OV031_BOOL_NEZ(flag)) {
        void *next_state = 0;
        switch (ai->active_cmd) {
        case 1:
            next_state = ai->st_flinch;
            break;
        case 2:
            ai->target_handle = PartyMgr_FindNearestMember(&OV_PTR(BossMotherCoreActor *, ai->actor)->pos);
            next_state = ai->st_idle;
            break;
        case 3:
            next_state = ai->st_cast;
            break;
        case 4:
            next_state = ai->st_rage;
            break;
        case 5:
            next_state = ai->st_summon;
            break;
        case 6:
            next_state = ai->st_meteor;
            break;
        case 7:
            next_state = ai->st_swipe;
            break;
        case 8:
            next_state = ai->st_beam;
            break;
        case 0:
            break;
        }
        if (OV031_BOOL_NEZ(next_state)) {
            StageStateMachine_QueueNext(ai, next_state);
            ai->pending_cmd = 0;
            ai->active_cmd = 0;
        }
    }
}
