// FUN_overlay_17__02121d2c - readable. matched: src/ov017/FUN_overlay_17__02121d2c.c
/* Play the dialogue window open animation, optionally sounding the window-open cue or snapping open. */
#define OV_SELF_02121D2C
#include "psz_ov017.h"

void StoryDialog_OpenWindow(char *dialog_ctrl, int animate)
{
    char *sprite = OV_CPTR(StorySpritePool_GetEntry(OV_U32_AT(dialog_ctrl, 0xf4)));

    if (sprite) {
        StorySprite_SetAnimTrack(sprite, 0, 0);
        if (animate == 1)
            StageAudio_PlayCue(0, 4, 0, 0, -1);
        else
            OV_S32_AT(sprite, 0x398) = 0xa000;
    }
}
