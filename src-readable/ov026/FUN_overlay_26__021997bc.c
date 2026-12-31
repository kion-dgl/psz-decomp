// FUN_overlay_26__021997bc - readable. matched: src/ov026/FUN_overlay_26__021997bc.c
/* Return whether Hildegigas animation event bit 1 flag bit (mask 0x2u) is set. */
#define OV_SELF_021997BC
#include "psz_ov026.h"

int EnemyRioh_HildegigasHasEventBit1(EnemyRiohGorillaActor *actor)
{
    return (actor->anim_event_flags & 0x2u) != 0;
}
