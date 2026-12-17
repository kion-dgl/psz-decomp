// FUN_overlay_29__0219a6d8 - readable. matched: src/ov029/FUN_overlay_29__0219a6d8.c
/* Allocate and construct the AI controller for an Arkzein actor. */
#define OV_SELF_0219A6D8
#include "psz_ov029.h"

void *EnemyArca_ArkzeinCreateAi(void)
{
    void *ai_obj = psz_new(ENEMY_ARCA_ARKZEIN_AI_SIZE);
    if (ai_obj)
        return EnemyArca_ArkzeinAiCtor(ai_obj);
    return ai_obj;
}
