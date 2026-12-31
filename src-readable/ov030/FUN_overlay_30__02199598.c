// FUN_overlay_30__02199598 - readable. matched: src/ov030/FUN_overlay_30__02199598.c
/* Toggle visibility of Phobos model part 1 (held blade). */
#define OV_SELF_02199598
#include "psz_ov030.h"

void EnemyShrine_PhobosSetHeldVisible(void *actor, int visible)
{
    OV030_CALL_SET_PART_VISIBLE(actor, 1, visible);
}
