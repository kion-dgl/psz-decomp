// FUN_overlay_30__021994dc - readable. matched: src/ov030/FUN_overlay_30__021994dc.c
/* Allocate and construct a Phobos/Zaphobos AI controller. */
#define OV_SELF_021994DC
#include "psz_ov030.h"

void *EnemyShrine_PhobosCreateAi(void)
{
    void *ai = psz_new(ENEMY_SHRINE_PHOBOS_AI_SIZE);
    if (ai)
        return EnemyShrine_PhobosAiCtor(ai);
    return ai;
}
