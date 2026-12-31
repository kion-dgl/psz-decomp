// FUN_overlay_27__0219b5ec - readable. matched: src/ov027/FUN_overlay_27__0219b5ec.c
/* Clear an animation-driven flag bit on the Tiger actor. */
#define OV_SELF_0219B5EC
#include "psz_ov027.h"

void EnemyMakara_TigerClearFlagBit(EnemyMakaraTigerActor *actor, unsigned int bit)
{
    actor->tiger_flags &= ~(1u << bit);
}
