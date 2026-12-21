// FUN_overlay_27__0219b674 - readable. matched: src/ov027/FUN_overlay_27__0219b674.c
/* Return nonzero if Tiger lunge movement flag bit 1 is set. */
#define OV_SELF_0219B674
#include "psz_ov027.h"

int EnemyMakara_TigerHasFlagBit1(EnemyMakaraTigerActor *actor)
{
    return (actor->tiger_flags & 2u) != 0;
}
