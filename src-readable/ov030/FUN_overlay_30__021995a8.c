// FUN_overlay_30__021995a8 - readable. matched: src/ov030/FUN_overlay_30__021995a8.c
/* Swap Phobos blade visibility to drawn when part event selector is 2. */
#define OV_SELF_021995A8
#include "psz_ov030.h"

void EnemyShrine_PhobosOnPartShow(void *actor, int selector)
{
    if (selector == 2) {
        ModelPartList_SetPartVisible(actor, 2, 0);
        ModelPartList_SetPartVisible(actor, 1, 1);
    }
}
