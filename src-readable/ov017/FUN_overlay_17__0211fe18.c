// FUN_overlay_17__0211fe18 - readable. matched: src/ov017/FUN_overlay_17__0211fe18.c
/* Load or hot-swap a full-screen story event picture CG and configure its split-pane visibility. */
#define OV_SELF_0211FE18
#include "psz_ov017.h"

void StoryBg_LoadEventPicture(int *bg_ctrl, int pic_id)
{
    char tex_path[32];
    void *sprite;
    int layout_mode;

    if (pic_id < 0 || pic_id >= 46)
        return;
    crt_snprintf(tex_path, 32, g_StoryBg_AssetPathTable[2], pic_id, g_StoryBg_AssetPathTable[3]);
    if (bg_ctrl[0] == -1)
        bg_ctrl[0] = StorySpritePool_LoadEntry(0, 0, g_StoryBg_AssetPathTable[1], tex_path, 0, 0);
    else {
        sprite = StorySpritePool_GetEntry(bg_ctrl[0]);
        if (sprite)
            StorySprite_ReloadTexPltt(sprite, tex_path, 0);
    }
    sprite = StorySpritePool_GetEntry(bg_ctrl[0]);
    if (sprite) {
        bg_ctrl[1] = 0;
        OV_S32_AT(sprite, 0x2ba8) = 500;
        StorySprite_SetNodeColor(sprite, 2, 0, OV_U32(bg_ctrl[1]) << 24);
        StorySprite_SetNodeHidden(sprite, 2, 0, 1);
        layout_mode = g_StoryBg_EventPicLayoutTable[pic_id];
        switch (layout_mode) {
        case -1:
            StorySprite_SetNodeHidden(sprite, 1, 1, 1);
            StorySprite_SetNodeHidden(sprite, 1, 2, 1);
            break;
        case 0:
            StorySprite_SetNodeHidden(sprite, 1, 1, 0);
            StorySprite_SetNodeHidden(sprite, 1, 2, 1);
            break;
        case 1:
            StorySprite_SetNodeHidden(sprite, 1, 1, 1);
            StorySprite_SetNodeHidden(sprite, 1, 2, 0);
            break;
        default:
            StorySprite_SetNodeHidden(sprite, 1, 1, 0);
            StorySprite_SetNodeHidden(sprite, 1, 2, 0);
            break;
        }
    }
    bg_ctrl[4] = 1;
    bg_ctrl[6] = 0;
    bg_ctrl[7] = 0;
}
