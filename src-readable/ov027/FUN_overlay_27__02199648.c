// FUN_overlay_27__02199648 - readable. matched: src/ov027/FUN_overlay_27__02199648.c
/* Allocate and construct a Armadillo AI controller. */
#define OV_SELF_02199648
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloAiFactory(void)
{
    void *ai = psz_new(ENEMY_MAKARA_ARMADILLO_AI_SIZE);
    if (ai)
        return EnemyMakara_ArmadilloAiCtor(ai);
    return ai;
}
