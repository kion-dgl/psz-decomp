// FUN_overlay_17__02121ca4 - readable. matched: src/ov017/FUN_overlay_17__02121ca4.c
/* Reveal a screen color filter node on the dialog overlay sprite with the given RGBA tint. */
#define OV_SELF_02121CA4
#include "psz_ov017.h"

void StoryDialog_StartFilter(char *dialog_ctrl, int filter_idx, int rgba_color)
{
    char *sprite = OV_CPTR(StorySpritePool_GetEntry(OV_U32_AT(dialog_ctrl, 0xf0)));

    if (sprite) {
        OV_S32_AT(sprite, 0x2bac) = 30;
        StorySprite_SetNodeHidden(sprite, filter_idx, 0, 0);
        StorySprite_SetNodeColor(sprite, filter_idx, 0, rgba_color);
    }
}
