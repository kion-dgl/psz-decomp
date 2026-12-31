// FUN_overlay_26__0219aadc - readable. matched: src/ov026/FUN_overlay_26__0219aadc.c
/* Return 1 if the Stagg AI is busy in a non-default state. */
#define OV_SELF_0219AADC
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyRioh_StaggAiIsBusy(EnemyRiohStaggAi *ai_ctrl)
{
    if (OV026_CPP_NOT_ONE(ai_ctrl->current_state == ai_ctrl->default_state))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
