// FUN_overlay_27__0219b664 - readable. matched: src/ov027/FUN_overlay_27__0219b664.c
/* Return 1 if Tiger animation flag bit 0 is set, else 0. */
#define OV_SELF_0219B664
#include "psz_ov027.h"

int EnemyMakara_TigerHasFlagBit0(EnemyMakaraTigerActor *actor)
{
    if (actor->tiger_flags & 1u)
        return 1;
    return 0;
}
