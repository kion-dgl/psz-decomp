// FUN_overlay_17__021204a8 - readable. matched: src/ov017/FUN_overlay_17__021204a8.c
/* Hide a character portrait either via fade-out state or by immediately destroying both sprite handles. */
#define OV_SELF_021204A8
#include "psz_ov017.h"

void StoryPortrait_HideCharacter(StoryPortraitMgr *mgr, int chara_id, int use_fade)
{
    int slot_idx;

    if (chara_id <= -1 || chara_id >= 33)
        return;
    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        if (mgr->active_slots[slot_idx] == chara_id) {
            mgr->active_slots[slot_idx] = -1;
            break;
        }
    }
    if (use_fade == 1) {
        mgr->entries[chara_id].state = 2;
        return;
    }
    if (mgr->entries[chara_id].active) {
        mgr->entries[chara_id].active = 0;
        StorySpritePool_DestroyEntry(mgr->entries[chara_id].main_sprite_id);
        mgr->entries[chara_id].main_sprite_id = -1;
        StorySpritePool_DestroyEntry(mgr->entries[chara_id].crossfade_sprite_id);
        mgr->entries[chara_id].crossfade_sprite_id = -1;
    }
}
