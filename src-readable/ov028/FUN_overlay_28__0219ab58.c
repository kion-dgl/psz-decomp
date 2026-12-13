// FUN_overlay_28__0219ab58 - readable. matched: src/ov028/FUN_overlay_28__0219ab58.c
/* Allocate and construct the Izmaela AI controller. */
#define OV_SELF_0219AB58
#include "psz_ov028.h"

void *EnemyParu_IzmaelaCreateAi(void)
{
    void *ai_mem = psz_new(ENEMY_PARU_IZMAELA_AI_SIZE);
    if (ai_mem)
        return EnemyParu_IzmaelaAiCtor(ai_mem);
    return ai_mem;
}
