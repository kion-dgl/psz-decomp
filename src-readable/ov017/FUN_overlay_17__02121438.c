// FUN_overlay_17__02121438 - readable. matched: src/ov017/FUN_overlay_17__02121438.c
/* Spawn a one-shot thunder flash effect positioned horizontally according to dir_mode. */
#define OV_SELF_02121438
#include "psz_ov017.h"

void StoryEffect_PlayThunder(int *effect_ctrl, int dir_mode)
{
    if (effect_ctrl[1] == -1) {
        int *sprite;

        effect_ctrl[1] = StorySpritePool_LoadEntry(
            0x56000,
            0x6c00,
            OV_CVPTR(g_StoryEffect_AssetPathTable[6]),
            OV_CVPTR(g_StoryEffect_AssetPathTable[8]),
            OV_CVPTR(g_StoryEffect_AssetPathTable[10]),
            0);
        sprite = OV17_S32PTR(StorySpritePool_GetEntry(effect_ctrl[1]));
        if (sprite) {
            StorySprite_SetAnimTrack(sprite, 0, 0);
            sprite[0x2ba8 / 4] = 184;
            StorySprite_SetNodePos(sprite, 0, 0, StoryEffect_GetDirOffsetX(dir_mode), 0);
        }
    }
}
