// FUN_overlay_22__0219d42c - readable. matched: src/ov022/FUN_overlay_22__0219d42c.c
/* Invoke Chaos's next-action selector when not playing transition track 14. */
#define OV_SELF_0219D42C
#include "psz_ov022.h"

void BossMech_ChaosStateIdleUpdate(void *self)
{
    if(BossMech_SubGetAnimId(self)!=14)BossMech_ChaosDecideFromIdle(self);
}
