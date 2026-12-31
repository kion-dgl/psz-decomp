// FUN_overlay_17__0212150c - readable. matched: src/ov017/FUN_overlay_17__0212150c.c
/* Load the stage-name banner sprite if needed and start playing the requested title scene. */
#define OV_SELF_0212150C
#include "psz_ov017.h"

void StoryStageTitle_Show(int *title_ctrl, int title_id)
{
    int *sprite;

    if (title_ctrl[0] == -1) {
        title_ctrl[0] = StorySpritePool_LoadEntry(
            0x40000,
            0x7000,
            OV_CVPTR(g_StoryStageTitle_AssetPaths[0]),
            OV_CVPTR(g_StoryStageTitle_AssetPaths[2]),
            OV_CVPTR(g_StoryStageTitle_AssetPaths[1]),
            0);
    }
    sprite = OV17_S32PTR(StorySpritePool_GetEntry(title_ctrl[0]));
    if (sprite) {
        StorySprite_SelectScene(sprite, title_id);
        StorySprite_SetAnimTrack(sprite, 0, 1);
    }
    title_ctrl[1] = 0;
    title_ctrl[2] = title_id;
}
