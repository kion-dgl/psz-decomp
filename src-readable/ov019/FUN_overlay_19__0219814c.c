// FUN_overlay_19__0219814c - readable. matched: src/ov019/FUN_overlay_19__0219814c.c
/* Clear an animation flag bit on Dark Falz and re-enable hitboxes 0-2 when bit 8 is cleared. */
#define OV_SELF_0219814C
#include "psz_ov019.h"

void BossDarkFalz_ClearAnimFlag(unsigned int *actor_words, int flag_bit)
{
    actor_words[53] &= ~(1u << flag_bit);
    if (flag_bit == 8) {
        G9EnemyPart_SetHitFlag(actor_words, 0, 1);
        G9EnemyPart_SetHitFlag(actor_words, 1, 1);
        G9EnemyPart_SetHitFlag(actor_words, 2, 1);
    }
}
