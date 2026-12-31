// FUN_overlay_27__02199940 - readable. matched: src/ov027/FUN_overlay_27__02199940.c
/* Allocate and construct a Mole AI controller. */
#define OV_SELF_02199940
#include "psz_ov027.h"

void *EnemyMakara_MoleAiFactory(void)
{
    void *ai = psz_new(ENEMY_MAKARA_MOLE_AI_SIZE);
    if (ai)
        return EnemyMakara_MoleAiCtor(ai);
    return ai;
}
