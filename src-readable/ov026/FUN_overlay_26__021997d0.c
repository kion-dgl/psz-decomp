// FUN_overlay_26__021997d0 - readable. matched: src/ov026/FUN_overlay_26__021997d0.c
/* Return whether Hildegigas animation event bit 2 flag bit (mask 0x4u) is set. */
#define OV_SELF_021997D0
#include "psz_ov026.h"

int EnemyRioh_HildegigasHasEventBit2(EnemyRiohGorillaActor *actor)
{
    return (actor->anim_event_flags & 0x4u) != 0;
}
