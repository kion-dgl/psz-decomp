// FUN_overlay_30__021995c8 - readable. matched: src/ov030/FUN_overlay_30__021995c8.c
/* Swap Phobos blade visibility back to sheathed when part event selector is 2. */
#define OV_SELF_021995C8
#include "psz_ov030.h"

void EnemyShrine_PhobosOnPartHide(void *actor, int selector)
{
    if (selector == 2) {
        ModelPartList_SetPartVisible(actor, 2, 1);
        ModelPartList_SetPartVisible(actor, 1, 0);
    }
}
