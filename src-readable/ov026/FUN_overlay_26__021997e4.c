// FUN_overlay_26__021997e4 - readable. matched: src/ov026/FUN_overlay_26__021997e4.c
/* Return whether Hildegigas animation event bit 3 flag bit (mask 0x8u) is set. */
#define OV_SELF_021997E4
#include "psz_ov026.h"

int EnemyRioh_HildegigasHasEventBit3(EnemyRiohGorillaActor *actor)
{
    return (actor->anim_event_flags & 0x8u) != 0;
}
