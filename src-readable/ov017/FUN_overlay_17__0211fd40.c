// FUN_overlay_17__0211fd40 - readable. matched: src/ov017/FUN_overlay_17__0211fd40.c
/* Load or hot-swap a story background texture/palette pair and reset background fade/scroll state. */
#define OV_SELF_0211FD40
#include "psz_ov017.h"

void StoryBg_LoadBackground(int *bg_ctrl, int bg_id)
{
    StoryBgPathPair paths;
    void *tex_path = 0;
    void *pltt_path = 0;
    int *sprite;

    crt_snprintf(paths.tex_path, 32, g_StoryBg_AssetPathTable[5], bg_id, g_StoryBg_AssetPathTable[0]);
    crt_snprintf(paths.pltt_path, 32, g_StoryBg_AssetPathTable[5], bg_id, g_StoryBg_AssetPathTable[6]);
    if (bg_id > -1) {
        tex_path = paths.tex_path;
        pltt_path = paths.pltt_path;
    }
    if (bg_ctrl[0] == -1)
        bg_ctrl[0] = StorySpritePool_LoadEntry(0, 0, g_StoryBg_AssetPathTable[4], tex_path, pltt_path, 0);
    else {
        sprite = OV17_S32PTR(StorySpritePool_GetEntry(bg_ctrl[0]));
        if (sprite)
            StorySprite_ReloadTexPltt(sprite, tex_path, pltt_path);
    }
    sprite = OV17_S32PTR(StorySpritePool_GetEntry(bg_ctrl[0]));
    if (sprite) {
        bg_ctrl[1] = 0;
        sprite[0xaea] = 500;
        StorySprite_SetNodeColor(sprite, 2, 0, OV_U32(bg_ctrl[1]) << 24);
        StorySprite_SetNodeHidden(sprite, 2, 0, 1);
    }
    bg_ctrl[4] = 0;
    bg_ctrl[5] = 0;
    bg_ctrl[6] = 0;
    bg_ctrl[7] = 0;
    bg_ctrl[8] = 0;
    bg_ctrl[9] = 0;
}
