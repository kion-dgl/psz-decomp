// FUN_overlay_26__02198300 - readable. matched: src/ov026/FUN_overlay_26__02198300.c
/* Return the Usanny AI controller's initial spawn state. */
#define OV_SELF_02198300
#include "psz_ov026.h"

void *EnemyRioh_UsannyAiGetInitialState(EnemyRiohUsannyAi *ai_ctrl)
{
    return ai_ctrl->state_spawn;
}
