// FUN_overlay_17__0211e8dc - readable. matched: src/ov017/FUN_overlay_17__0211e8dc.c
/* Switch a StorySprite to the requested scene index, reset playback, and rebuild its quad list. */
#define OV_SELF_0211E8DC
#include "psz_ov017.h"

void StorySprite_SelectScene(char *sprite, int scene_idx)
{
    if (scene_idx >= 0) {
        OV_S32_AT(sprite, 11172) = 1;
        OV_S32_AT(sprite, 916) = 0;
        OV_S32_AT(sprite, 11168) = 0;
        OV_S32_AT(sprite, 920) = 0;
        OV_S32_AT(sprite, 912) = scene_idx;
        OV_VPTR_AT(sprite, 908) = OV_PTR_AT(StorySpriteSceneTable *, sprite, 904)->scenes[OV_S32_AT(sprite, 912)];
        StorySprite_BuildSceneQuads(sprite, OV_OFF_PTR(sprite, 928), OV_VPTR_AT(sprite, 908));
    }
}
