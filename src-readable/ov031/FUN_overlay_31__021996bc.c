// FUN_overlay_31__021996bc - readable. matched: src/ov031/FUN_overlay_31__021996bc.c
/* Initialize Blade spawn position on the 5x5 grid, show its mesh, and bind its orb. */
#define OV_SELF_021996BC
#include "psz_ov031.h"

void BossMother_BladeInitPosition(BossMotherBladeActor *blade)
{
    BossMotherVec3 spawn_pos;

    BossMother_GridCellToWorldPos(&spawn_pos, BossMother_GridGetInstance(), &blade->cur_cell);
    spawn_pos.y = g_BossMother_BladeParams[3];
    blade->pos = spawn_pos;
    blade->yaw = g_BossMother_BladeStartYaws[blade->blade_slot];
    ModelPartList_SetPartVisible(blade, blade->anim_channel, 1);
    BossMother_OrbPartBind(&blade->orb, blade, blade->orb_part_index);
}
