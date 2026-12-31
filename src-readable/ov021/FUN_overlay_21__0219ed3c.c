// FUN_overlay_21__0219ed3c - readable. matched: src/ov021/FUN_overlay_21__0219ed3c.c
/* Disable boss part hitboxes, command tentacles into mode 3, and reset transform timers. */
#define OV_SELF_0219ED3C
#include "psz_ov021.h"

void BossOctoDiablo_State15PhaseTransformEnter(int *state)
{
    int *owner = OV_PTR(int *, state[1]);
    char *tentacles = OV_CPTR(owner[59]);
    int idx;
    for (idx = 0; idx < 4; idx++)
        OV021_S32_STRIDE(tentacles, idx, 188, 24) = 3;
    G9EnemyPart_SetHitFlag(owner, 0, 0);
    G9EnemyPart_SetHitFlag(owner, 1, 0);
    state[3] = 0;
    state[4] = g_BossOctoDiablo_FxZero;
    state[5] = 0;
}
