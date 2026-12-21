// FUN_overlay_26__021991f0 - readable. matched: src/ov026/FUN_overlay_26__021991f0.c
/* Return the Reyhound AI controller's initial spawn state. */
#define OV_SELF_021991F0
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundAiGetInitialState(EnemyRiohReyhoundAi *ai_ctrl)
{
    return ai_ctrl->state_spawn;
}
