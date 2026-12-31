// FUN_overlay_26__0219971c - readable. matched: src/ov026/FUN_overlay_26__0219971c.c
/* Clear an animation event flag bit on the Hildegigas actor. */
#define OV_SELF_0219971C
#include "psz_ov026.h"

void EnemyRioh_HildegigasClearEventBit(EnemyRiohGorillaActor *actor, unsigned int bit)
{
    actor->anim_event_flags &= ~(1u << bit);
}
