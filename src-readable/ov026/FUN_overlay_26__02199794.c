// FUN_overlay_26__02199794 - readable. matched: src/ov026/FUN_overlay_26__02199794.c
/* Return whether Hildegigas animation event bit 4 flag bit (mask 0x10u) is set. */
#define OV_SELF_02199794
#include "psz_ov026.h"

int EnemyRioh_HildegigasHasEventBit4(EnemyRiohGorillaActor *actor)
{
    return (actor->anim_event_flags & 0x10u) != 0;
}
