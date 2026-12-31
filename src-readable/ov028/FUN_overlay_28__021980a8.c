// FUN_overlay_28__021980a8 - readable. matched: src/ov028/FUN_overlay_28__021980a8.c
/* Allocate and construct the Pobomma AI controller. */
#define OV_SELF_021980A8
#include "psz_ov028.h"

void *EnemyParu_PobommaCreateAi(void)
{
    void *ai_mem = psz_new(ENEMY_PARU_POBOMMA_AI_SIZE);
    if (ai_mem)
        return EnemyParu_PobommaAiCtor(ai_mem);
    return ai_mem;
}
