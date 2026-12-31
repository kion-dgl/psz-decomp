// FUN_overlay_17__021205c0 - readable. matched: src/ov017/FUN_overlay_17__021205c0.c
/* Switch an active character portrait's facial expression to face_id with crossfade setup. */
#define OV_SELF_021205C0
#include "psz_ov017.h"

void StoryPortrait_SetFace(StoryPortraitMgr *mgr, int chara_id, int face_id)
{
    void *main_sprite, *fade_sprite;
    int part_idx;

    if (chara_id <= -1 || chara_id >= 33)
        return;
    if (!mgr->entries[chara_id].active)
        return;
    main_sprite = StorySpritePool_GetEntry(mgr->entries[chara_id].main_sprite_id);
    if (main_sprite) {
        StorySprite_SelectScene(main_sprite, face_id);
        for (part_idx = 0; part_idx < 3; part_idx++)
            StorySprite_SetNodeHidden(main_sprite, part_idx, 0, 1);
        StorySprite_SetNodeHidden(main_sprite, mgr->entries[chara_id].pos_slot, 0, 0);
    }
    fade_sprite = StorySpritePool_GetEntry(mgr->entries[chara_id].crossfade_sprite_id);
    if (fade_sprite) {
        StorySprite_SelectScene(fade_sprite, mgr->entries[chara_id].face_id);
        for (part_idx = 0; part_idx < 3; part_idx++)
            StorySprite_SetNodeHidden(fade_sprite, part_idx, 0, 1);
        StorySprite_SetNodeHidden(fade_sprite, mgr->entries[chara_id].pos_slot, 0, 0);
    }
    mgr->entries[chara_id].face_id = face_id;
    mgr->entries[chara_id].alpha = 0;
    mgr->entries[chara_id].state = 3;
}
