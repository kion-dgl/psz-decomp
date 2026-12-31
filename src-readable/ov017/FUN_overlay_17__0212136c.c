// FUN_overlay_17__0212136c - readable. matched: src/ov017/FUN_overlay_17__0212136c.c
/* Spawn the looping snow weather effect sprite if neither rain nor snow is currently active. */
#define OV_SELF_0212136C
#include "psz_ov017.h"

void StoryEffect_StartSnow(int *effect_ctrl)
{
    int *sprite;

    if (effect_ctrl[2] == -1 && effect_ctrl[3] == -1) {
        effect_ctrl[3] = StorySpritePool_LoadEntry(
            0x54000,
            0x6800,
            OV_CVPTR(g_StoryEffect_AssetPathTable[9]),
            OV_CVPTR(g_StoryEffect_AssetPathTable[0]),
            OV_CVPTR(g_StoryEffect_AssetPathTable[11]),
            0);
        sprite = OV17_S32PTR(StorySpritePool_GetEntry(effect_ctrl[3]));
        if (sprite) {
            StorySprite_SetAnimTrack(sprite, 0, 1);
            sprite[0x2ba8 / 4] = 152;
        }
    }
}
