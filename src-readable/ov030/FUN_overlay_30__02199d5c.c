// FUN_overlay_30__02199d5c - readable. matched: src/ov030/FUN_overlay_30__02199d5c.c
/* Trigger an advance or retreat dash when accumulated far or close damage exceeds 20% max HP. */
#define OV_SELF_02199D5C
#include "psz_ov030.h"

int EnemyShrine_PhobosAiTryDamageDash(EnemyShrinePhobosAi *ai)
{
    int dmg_thresh = OV030_FX_MUL_I(ai->actor->max_hp, 819);
    if (ai->far_dmg_accum >= dmg_thresh) {
        ai->far_dmg_accum = 0;
        ai->pending_dash_mode = 0;
        ai->pending_dash_dur = g_EnemyShrine_PhobosAiParams[7];
        ai->pending_dash_turn = 910;
        StageStateMachine_QueueNext(ai, ai->dash_state);
        return 1;
    }
    if (ai->close_dmg_accum >= dmg_thresh) {
        ai->close_dmg_accum = 0;
        ai->pending_dash_mode = 1;
        ai->pending_dash_dur = g_EnemyShrine_PhobosAiParams[6];
        ai->pending_dash_turn = 2275;
        StageStateMachine_QueueNext(ai, ai->dash_state);
        return 1;
    }
    return 0;
}
