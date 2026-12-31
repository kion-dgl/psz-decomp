// FUN_overlay_30__02198ef4 - readable. matched: src/ov030/FUN_overlay_30__02198ef4.c
/* Allocate and construct an Eulad AI controller. */
#define OV_SELF_02198EF4
#include "psz_ov030.h"

void *EnemyShrine_EuladCreateAi(void)
{
    void *ai = psz_new(ENEMY_SHRINE_EULAD_AI_SIZE);
    if (ai)
        return EnemyShrine_EuladAiCtor(ai);
    return ai;
}
