// FUN_overlay_17__02124914 - readable. matched: src/ov017/FUN_overlay_17__02124914.c
/* Script command FadeIn(color): fade in both screens from white (1) or black (default) and wait 15 frames. */
#define OV_SELF_02124914
#include "psz_ov017.h"

void StoryCmd_FadeIn(void *vm)
{
    int color_sel = StoryScript_PopInt(vm);
    int fade_color = 2;

    if (color_sel == 1)
        fade_color = 1;
    ScreenFade_Start(0, 1, fade_color);
    StoryScript_SetWaitFrames(vm, 15);
}
