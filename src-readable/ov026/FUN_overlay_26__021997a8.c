// FUN_overlay_26__021997a8 - readable. matched: src/ov026/FUN_overlay_26__021997a8.c
/* Return whether Hildegigas animation event bit 5 flag bit (mask 0x20u) is set. */
#define OV_SELF_021997A8
#include "psz_ov026.h"

int EnemyRioh_HildegigasHasEventBit5(EnemyRiohGorillaActor *actor)
{
    return (actor->anim_event_flags & 0x20u) != 0;
}
