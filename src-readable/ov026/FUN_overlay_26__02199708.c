// FUN_overlay_26__02199708 - readable. matched: src/ov026/FUN_overlay_26__02199708.c
/* Set an animation event flag bit on the Hildegigas actor. */
#define OV_SELF_02199708
#include "psz_ov026.h"

void EnemyRioh_HildegigasSetEventBit(EnemyRiohGorillaActor *actor, unsigned int bit)
{
    actor->anim_event_flags |= (1u << bit);
}
