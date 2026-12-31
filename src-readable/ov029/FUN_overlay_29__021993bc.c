// FUN_overlay_29__021993bc - readable. matched: src/ov029/FUN_overlay_29__021993bc.c
/* Allocate and construct the AI controller for a Korse actor. */
#define OV_SELF_021993BC
#include "psz_ov029.h"

void *EnemyArca_KorseCreateAi(void)
{
    void *ai_obj = psz_new(ENEMY_ARCA_KORSE_AI_SIZE);
    if (ai_obj)
        return EnemyArca_KorseAiCtor(ai_obj);
    return ai_obj;
}
