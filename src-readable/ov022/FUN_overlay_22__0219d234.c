// FUN_overlay_22__0219d234 - readable. matched: src/ov022/FUN_overlay_22__0219d234.c
/* Enter Chaos's intro pose state, choosing animation variant by boss species. */
#define OV_SELF_0219D234
#include "psz_ov022.h"

void BossMech_ChaosStateIntroEnter(void *p) {
    int animation;
    BossMech_SubSetVisible(p, 1);
    BossMech_SubSetHitFlags(p, 0);
    animation = 0;
    switch (BossMech_SubGetBossKind(p)) {
    case 0x3f:
        break;
    case 0x41:
        animation = 2;
        break;
    }
    BossMech_SubPlayAnim(p, animation);
}
