// FUN_overlay_21__021983e0 - readable. matched: src/ov021/FUN_overlay_21__021983e0.c
/* Allocate and construct the 276-byte Octo Diablo AI state host. */
#define OV_SELF_021983E0
#include "psz_ov021.h"

void *BossOctoDiablo_CreateAi(void)
{
    void *ai = psz_new(276);
    if (ai)
        ai = BossOctoDiablo_AiCtor(ai);
    return ai;
}
