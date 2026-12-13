// FUN_overlay_31__02199440 - readable. matched: src/ov031/FUN_overlay_31__02199440.c
/* Construct a Mother Trinity Blade actor, assign its slot 0..2, and claim its start cell. */
#define OV_SELF_02199440
#include "psz_ov031.h"

void *BossMother_BladeCtor(BossMotherBladeActor *blade, unsigned int actor_id, unsigned int res_id)
{
    void *pool, *grid;
    int pool_rec[2];

    EnemyActor_Ctor(blade, actor_id, res_id);
    blade->vtable = g_BossMother_BladeVtable;
    blade->phase_flags = 0;
    blade->blade_slot = BOSS_MOTHER_HANDLE_NONE;
    blade->cur_cell = -1;
    blade->reserved_cell = -1;
    blade->anim_channel = BOSS_MOTHER_HANDLE_NONE;
    blade->orb_part_index = BOSS_MOTHER_HANDLE_NONE;
    blade->hit_group = BOSS_MOTHER_HANDLE_NONE;
    blade->aura_handle = g_BossMother_HandleNone;
    BossMother_OrbPartCtor(&blade->orb);
    blade->haste_timer = g_BossMother_ZeroFx;
    blade->aura_timer = OV_U32(g_BossMother_ZeroFx);
    pool = OV031_ACTION_POOL();
    switch (ActionEntryPool_CountByKey(pool, 1)) {
    case 0:
        blade->blade_slot = 0;
        blade->anim_channel = 0;
        blade->orb_part_index = 3;
        blade->hit_group = 0;
        break;
    case 1:
        blade->blade_slot = 1;
        blade->anim_channel = 1;
        blade->orb_part_index = 4;
        blade->hit_group = 1;
        break;
    case 2:
        blade->blade_slot = 2;
        blade->anim_channel = 2;
        blade->orb_part_index = 5;
        blade->hit_group = 2;
        break;
    default:
        blade->blade_slot = 0;
        blade->anim_channel = 0;
        blade->orb_part_index = 3;
        blade->hit_group = 0;
        break;
    }
    pool_rec[0] = 0;
    pool_rec[1] = 0;
    FieldCache_InsertOrUpdate(pool, blade->actor_id, 1, pool_rec, 8, 0);
    blade->cur_cell = g_BossMother_BladeStartCells[blade->blade_slot];
    grid = BossMother_GridGetInstance();
    BossMother_GridReserveCell(grid, &blade->cur_cell);
    BossMother_GridOccupyCell(grid, &blade->cur_cell);
    ModelPartList_SetPartVisible(blade, 0, 0);
    ModelPartList_SetPartVisible(blade, 1, 0);
    ModelPartList_SetPartVisible(blade, 2, 0);
    ModelPartList_SetPartVisible(blade, 3, 0);
    ModelPartList_SetPartVisible(blade, 4, 0);
    ModelPartList_SetPartVisible(blade, 5, 0);
    G9EnemyPart_SetHitFlag(blade, 0, 0);
    G9EnemyPart_SetHitFlag(blade, 1, 0);
    G9EnemyPart_SetHitFlag(blade, 2, 0);
    blade->lock_kind = 16;
    return blade;
}
