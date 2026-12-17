// FUN_overlay_27__0219b5d8 - readable. matched: src/ov027/FUN_overlay_27__0219b5d8.c
/* Set an animation-driven flag bit on the Tiger actor. */
#define OV_SELF_0219B5D8
#include "psz_ov027.h"

void EnemyMakara_TigerSetFlagBit(EnemyMakaraTigerActor *actor, unsigned int bit)
{
    actor->tiger_flags |= (1u << bit);
}
