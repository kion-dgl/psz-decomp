// FUN_overlay_17__02121cd8 - readable. matched: src/ov017/FUN_overlay_17__02121cd8.c
/* Hide a specific screen color filter node, or all four filter nodes when filter_idx is -1. */
#define OV_SELF_02121CD8
#include "psz_ov017.h"

void StoryDialog_EndFilter(int *dialog_ctrl, int filter_idx)
{
    void *sprite = StorySpritePool_GetEntry(dialog_ctrl[60]);

    if (sprite) {
        if (filter_idx == -1) {
            StorySprite_SetNodeHidden(sprite, 3, 0, 1);
            StorySprite_SetNodeHidden(sprite, 1, 0, 1);
            StorySprite_SetNodeHidden(sprite, 2, 0, 1);
            StorySprite_SetNodeHidden(sprite, 0, 0, 1);
        } else
            StorySprite_SetNodeHidden(sprite, filter_idx, 0, 1);
    }
}
