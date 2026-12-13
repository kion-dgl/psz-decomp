// FUN_overlay_28__021990bc - readable. matched: src/ov028/FUN_overlay_28__021990bc.c
/* Allocate and construct the Frunaked AI controller. */
#define OV_SELF_021990BC
#include "psz_ov028.h"

void *EnemyParu_FrunakedCreateAi(void)
{
    void *ai_mem = psz_new(ENEMY_PARU_FRUNAKED_AI_SIZE);
    if (ai_mem)
        return EnemyParu_FrunakedAiCtor(ai_mem);
    return ai_mem;
}
