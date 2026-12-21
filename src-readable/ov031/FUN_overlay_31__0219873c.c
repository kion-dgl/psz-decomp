// FUN_overlay_31__0219873c - readable. matched: src/ov031/FUN_overlay_31__0219873c.c
/* Bind the orb part controller to its owner blade actor and model part index. */
#define OV_SELF_0219873C
#include "psz_ov031.h"

void BossMother_OrbPartBind(BossMotherOrbPart *orb, void *blade, int part_index)
{
    int home_pos[3];

    orb->owner_actor = blade;
    orb->part_index = part_index;
    BossMother_OrbPartCalcHomePos(home_pos, orb);
    ModelPartList_SetPartOffset(blade, part_index, home_pos);
    ModelPartList_SetPartVisible(blade, part_index, 1);
}
