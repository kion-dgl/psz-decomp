// FUN_overlay_28__0219a18c - readable. matched: src/ov028/FUN_overlay_28__0219a18c.c
/* Allocate and construct the Bolix AI controller. */
#define OV_SELF_0219A18C
#include "psz_ov028.h"

void *EnemyParu_BolixCreateAi(void)
{
    void *ai_mem = psz_new(ENEMY_PARU_BOLIX_AI_SIZE);
    if (ai_mem)
        return EnemyParu_BolixAiCtor(ai_mem);
    return ai_mem;
}
