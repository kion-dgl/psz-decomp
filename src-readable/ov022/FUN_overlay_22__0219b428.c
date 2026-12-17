// FUN_overlay_22__0219b428 - readable. matched: src/ov022/FUN_overlay_22__0219b428.c
/* Refresh Mobius ground shadow aura visibility (hidden during combined state 2). */
#define OV_SELF_0219B428
#include "psz_ov022.h"

void BossMech_MobiusUpdateShadow(unsigned int *p) {
    int enabled = 1;
    if (p[17] == 2)
        enabled = 0;
    BossMech_SubUpdateShadowAura(p, enabled, enabled, 0);
}
