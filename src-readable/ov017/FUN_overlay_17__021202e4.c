// FUN_overlay_17__021202e4 - readable. matched: src/ov017/FUN_overlay_17__021202e4.c
/* Load and display a character portrait (up to two active slots) with position, face, and fade mode. */
#define OV_SELF_021202E4
#define OV17_THUMB_CALLS_ARM
#include "psz_ov017.h"

void StoryPortrait_ShowCharacter(
    StoryPortraitMgr *mgr,
    int chara_id,
    int pos_slot,
    int face_id,
    int fade_in)
{
    char dscse_path[32], tex_path[32], pltt_path[32];
    StoryPortraitVramPair tex_slots, pltt_slots;
    unsigned int tex_vram, pltt_vram, *sprite;
    int slot_idx, free_slot;

    if (chara_id <= -1 || chara_id >= 33)
        return;
    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        if (mgr->active_slots[slot_idx] == chara_id) {
            if (face_id != mgr->entries[chara_id].face_id)
                StoryPortrait_SetFace(mgr, chara_id, face_id);
            if (pos_slot != mgr->entries[chara_id].pos_slot)
                StoryPortrait_SetPosition(mgr, chara_id, pos_slot);
            return;
        }
    }
    free_slot = -1;
    for (slot_idx = 0; slot_idx < 2; slot_idx++) {
        if (mgr->active_slots[slot_idx] == -1) {
            free_slot = slot_idx;
            mgr->active_slots[slot_idx] = chara_id;
            break;
        }
    }
    if (free_slot < 0 || free_slot >= 2)
        return;
    if (OV_PTR(StoryPortraitEntry *, mgr)[chara_id].main_sprite_id == 1)
        return;
    Mem_FillZeroBytes(&mgr->entries[chara_id], 0, 40);
    mgr->entries[chara_id].active = 1;
    crt_snprintf(dscse_path, 32, g_StoryPortrait_AssetPathTable[1], chara_id, g_StoryPortrait_AssetPathTable[0]);
    crt_snprintf(tex_path, 32, g_StoryPortrait_AssetPathTable[1], chara_id, g_StoryPortrait_AssetPathTable[3]);
    crt_snprintf(pltt_path, 32, g_StoryPortrait_AssetPathTable[1], chara_id, g_StoryPortrait_AssetPathTable[2]);
    tex_slots = g_StoryPortrait_VramSlotTable.tex_vram;
    pltt_slots = g_StoryPortrait_VramSlotTable.pltt_vram;
    mgr->entries[chara_id].alpha = (fade_in == 0) ? 255 : 0;
    tex_vram = tex_slots.slot_addr[free_slot];
    pltt_vram = pltt_slots.slot_addr[free_slot];
    mgr->entries[chara_id].main_sprite_id = StorySpritePool_LoadEntry(tex_vram, pltt_vram, dscse_path, tex_path, pltt_path, 0);
    sprite = OV17_U32PTR(StorySpritePool_GetEntry(mgr->entries[chara_id].main_sprite_id));
    if (sprite) {
        sprite[0x2ba8 / 4] = 400;
        sprite[0x2bac / 4] = 1;
    }
    mgr->entries[chara_id].crossfade_sprite_id = StorySpritePool_LoadEntry(tex_vram, pltt_vram, dscse_path, 0, 0, 0);
    sprite = OV17_U32PTR(StorySpritePool_GetEntry(mgr->entries[chara_id].crossfade_sprite_id));
    if (sprite) {
        sprite[0x2ba8 / 4] = 300;
        sprite[0x2bac / 4] = 2;
    }
    StoryPortrait_SetPosition(mgr, chara_id, pos_slot);
    StoryPortrait_SetFace(mgr, chara_id, face_id);
    sprite = OV17_U32PTR(StorySpritePool_GetEntry(mgr->entries[chara_id].crossfade_sprite_id));
    if (sprite) {
        StorySprite_SelectScene(sprite, face_id);
        for (slot_idx = 0; slot_idx < 3; slot_idx++)
            StorySprite_SetNodeHidden(sprite, slot_idx, 0, 1);
    }
    mgr->entries[chara_id].state = 0;
}
