// FUN_overlay_31__0219a578 - readable. matched: src/ov031/FUN_overlay_31__0219a578.c
/* Update Blade AI controller: broadcast pending host command and transition active state. */
#define OV_SELF_0219A578
#include "psz_ov031.h"

void BossMother_BladeAiUpdate(BossMotherBladeAi *ai)
{
    if (GameConfig_IsLocalPlayerContext(&g_BossMother_GameConfig) == 1 && ai->pending_cmd) {
        BossMother_BladeSendNetCmd(ai->actor, ai->pending_cmd);
        ai->pending_cmd = 0;
    }
    if (OV031_IS_TRUE(ai->current_state == ai->default_state)) {
        void *next_state = 0;
        switch (ai->active_cmd) {
        case 1:
            ai->target_handle = PartyMgr_FindNearestMember(&OV_PTR(BossMotherBladeActor *, ai->actor)->pos);
            next_state = ai->st_idle;
            break;
        case 2:
            next_state = ai->st_jump;
            break;
        case 3:
            next_state = ai->st_turn;
            break;
        case 4:
            next_state = ai->st_combo;
            break;
        case 5:
            next_state = ai->st_flinch;
            break;
        case 6:
            next_state = ai->st_attack;
            break;
        }
        if (next_state) {
            StageStateMachine_QueueNext(ai, next_state);
            ai->pending_cmd = 0;
            ai->active_cmd = 0;
        }
    }
}
