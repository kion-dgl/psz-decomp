// FUN_overlay_26__021986ac - readable. matched: src/ov026/FUN_overlay_26__021986ac.c
/* Allocate and construct a Usanny AI controller. */
#define OV_SELF_021986AC
#include "psz_ov026.h"

void *EnemyRioh_UsannyCreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_RIOH_USANNY_AI_SIZE);
    if (ai_ctrl)
        return EnemyRioh_UsannyAiCtor(ai_ctrl);
    return ai_ctrl;
}
