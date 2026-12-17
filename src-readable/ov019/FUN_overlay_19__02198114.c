// FUN_overlay_19__02198114 - readable. matched: src/ov019/FUN_overlay_19__02198114.c
/* Set an animation flag bit on Dark Falz and disable hitboxes 0-2 when bit 8 is raised. */
#define OV_SELF_02198114
#include "psz_ov019.h"

void BossDarkFalz_SetAnimFlag(unsigned int *actor_words, int flag_bit)
{
    actor_words[53] |= 1u << flag_bit;
    if (flag_bit == 8) {
        G9EnemyPart_SetHitFlag(actor_words, 0, 0);
        G9EnemyPart_SetHitFlag(actor_words, 1, 0);
        G9EnemyPart_SetHitFlag(actor_words, 2, 0);
    }
}
