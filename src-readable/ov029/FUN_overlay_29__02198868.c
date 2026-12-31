// FUN_overlay_29__02198868 - readable. matched: src/ov029/FUN_overlay_29__02198868.c
/* Allocate and construct the AI controller for a Finjer actor. */
#define OV_SELF_02198868
#include "psz_ov029.h"

void *EnemyArca_FinjerCreateAi(void)
{
    void *ai_obj = psz_new(ENEMY_ARCA_FINJER_AI_SIZE);
    if (ai_obj)
        return EnemyArca_FinjerAiCtor(ai_obj);
    return ai_obj;
}
