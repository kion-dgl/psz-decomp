// FUN_overlay_27__0219aab0 - readable. matched: src/ov027/FUN_overlay_27__0219aab0.c
/* Allocate and construct a Bat AI controller. */
#define OV_SELF_0219AAB0
#include "psz_ov027.h"

void *EnemyMakara_BatAiFactory(void)
{
    void *ai = psz_new(ENEMY_MAKARA_BAT_AI_SIZE);
    if (ai)
        return EnemyMakara_BatAiCtor(ai);
    return ai;
}
