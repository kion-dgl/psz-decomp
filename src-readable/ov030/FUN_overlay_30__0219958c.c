// FUN_overlay_30__0219958c - readable. matched: src/ov030/FUN_overlay_30__0219958c.c
/* Toggle visibility of Phobos model part 2 (sheathed blade). */
#define OV_SELF_0219958C
#include "psz_ov030.h"

void EnemyShrine_PhobosSetSheathedVisible(void *actor, int visible)
{
    OV030_CALL_SET_PART_VISIBLE(actor, 2, visible);
}
