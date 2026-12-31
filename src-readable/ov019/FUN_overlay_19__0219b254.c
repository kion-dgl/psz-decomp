// FUN_overlay_19__0219b254 - readable. matched: src/ov019/FUN_overlay_19__0219b254.c
/* Transition Dark Falz's AI state machine into the death state and lock further transitions. */
#define OV_SELF_0219B254
#include "psz_ov019.h"

void BossDarkFalz_AiEnterDeath(unsigned int *ai_ctrl)
{
    StageStateMachine_QueueNext(ai_ctrl, OV_VPTR(ai_ctrl[14]));
    ai_ctrl[11] |= 1;
}
