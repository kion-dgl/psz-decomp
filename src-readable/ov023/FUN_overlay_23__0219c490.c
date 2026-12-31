// FUN_overlay_23__0219c490 - readable. matched: src/ov023/FUN_overlay_23__0219c490.c
/* Allocate and initialize the Mother AI state-transition queue. */
#define OV_SELF_0219C490
#include "psz_ov023.h"

void EnemyTower_MotherQueueInit(EnemyTowerMotherAiQueueHost *ai_host)
{
    int st_0 = ai_host->state_slots[0];
    int st_1 = ai_host->state_slots[1];
    int st_3 = ai_host->state_slots[3];
    int st_4 = ai_host->state_slots[4];
    int st_5 = ai_host->state_slots[5];
    int st_6 = ai_host->state_slots[6];
    int st_7 = ai_host->state_slots[7];
    int st_8 = ai_host->state_slots[8];
    int st_10 = ai_host->state_slots[10];
    int st_11 = ai_host->state_slots[11];
    int st_12 = ai_host->state_slots[12];
    EnemyTowerQueueItem seed_items[11] = {
        { &st_0, 1 }, { &st_1, 1 }, { &st_3, 1 }, { &st_4, 1 },
        { &st_5, 1 }, { &st_6, 1 }, { &st_7, 1 }, { &st_8, 1 },
        { &st_10, 1 }, { &st_11, 1 }, { &st_12, 1 },
    };
    int slot_idx;
    EnemyTowerQueueTail *tail_ptr;

    ai_host->items = OV_PTR(EnemyTowerQueueItem *, psz_new_array(sizeof(seed_items)));
    ai_host->item_count = 11;
    for (slot_idx = 0; slot_idx < 11; slot_idx++) {
        EnemyTowerQueueItem *src_item = &seed_items[slot_idx];
        EnemyTowerQueueItem *base_items = ai_host->items;
        EnemyTowerQueueItem *dst_item = &base_items[slot_idx];
        int elem_cnt = src_item->count;
        int copy_idx;
        dst_item->count = elem_cnt;
        dst_item->values = OV_PTR(int *, psz_new_array(OV_U32(elem_cnt) * 4));
        for (copy_idx = 0; copy_idx < elem_cnt; copy_idx++)
            dst_item->values[copy_idx] = src_item->values[copy_idx];
    }
    tail_ptr = &ai_host->tail;
    tail_ptr->prev_slot = -1;
    tail_ptr->cur_slot = -1;
    tail_ptr->prev_slot = 0;
}
