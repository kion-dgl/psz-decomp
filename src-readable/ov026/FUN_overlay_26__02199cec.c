// FUN_overlay_26__02199cec - readable. matched: src/ov026/FUN_overlay_26__02199cec.c
/* Return the Hildegigas AI controller's initial spawn state. */
#define OV_SELF_02199CEC
#include "psz_ov026.h"

void *EnemyRioh_HildegigasAiGetInitialState(EnemyRiohHildegigasAi *ai_ctrl)
{
    return ai_ctrl->state_spawn;
}
