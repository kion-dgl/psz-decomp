// FUN_overlay_21__0219a7d0 - readable. matched: src/ov021/FUN_overlay_21__0219a7d0.c
/* Zero the four per-player aggro accumulator words on the AI host. */
#define OV_SELF_0219A7D0
#include "psz_ov021.h"

void BossOctoDiablo_AiClearAggroTable(char *ai)
{
    int idx;
    for (idx = 0; idx < 4; idx++)
        OV021_U32_BASE_IDX(ai, 0xe4, idx, 4) = 0;
}
