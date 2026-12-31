// FUN_overlay_17__021213d4 - readable. matched: src/ov017/FUN_overlay_17__021213d4.c
/* Spawn a one-shot snowball impact effect positioned horizontally according to dir_mode. */
#define OV_SELF_021213D4
#include "psz_ov017.h"

void StoryEffect_PlaySnowBall(int *effect_ctrl, int dir_mode)
{
    if (effect_ctrl[0] == -1) {
        int *sprite;

        effect_ctrl[0] = StorySpritePool_LoadEntry(
            0x56000,
            0x6c00,
            OV_CVPTR(g_StoryEffect_AssetPathTable[4]),
            OV_CVPTR(g_StoryEffect_AssetPathTable[5]),
            OV_CVPTR(g_StoryEffect_AssetPathTable[1]),
            0);
        sprite = OV17_S32PTR(StorySpritePool_GetEntry(effect_ctrl[0]));
        if (sprite) {
            StorySprite_SetAnimTrack(sprite, 0, 0);
            sprite[0x2ba8 / 4] = 200;
            StorySprite_SetNodePos(sprite, 0, 0, StoryEffect_GetDirOffsetX(dir_mode), 0);
        }
    }
}
