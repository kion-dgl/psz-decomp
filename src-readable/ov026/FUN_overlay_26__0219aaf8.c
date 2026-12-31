// FUN_overlay_26__0219aaf8 - readable. matched: src/ov026/FUN_overlay_26__0219aaf8.c
/* Return the Stagg AI controller's initial spawn state. */
#define OV_SELF_0219AAF8
#include "psz_ov026.h"

void *EnemyRioh_StaggAiGetInitialState(EnemyRiohStaggAi *ai_ctrl)
{
    return ai_ctrl->state_spawn;
}
