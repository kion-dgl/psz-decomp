// FUN_overlay_27__0219b5c4 - readable. matched: src/ov027/FUN_overlay_27__0219b5c4.c
/* Allocate and construct a Tiger AI controller. */
#define OV_SELF_0219B5C4
#include "psz_ov027.h"

void *EnemyMakara_TigerAiFactory(void)
{
    void *ai = psz_new(ENEMY_MAKARA_TIGER_AI_SIZE);
    if (ai)
        return EnemyMakara_TigerAiCtor(ai);
    return ai;
}
