// FUN_overlay_17__0212495c - readable. matched: src/ov017/FUN_overlay_17__0212495c.c
/* Script command FadeInMain(color): fade in the main screen from white (1) or black and wait 15 frames. */
#define OV_SELF_0212495C
#include "psz_ov017.h"

void StoryCmd_FadeInMain(void *vm)
{
    unsigned int color_sel = StoryScript_PopInt(vm);
    int fade_color = 2;

    if (color_sel == 1)
        fade_color = 1;
    ScreenFade_Start(1, 1, fade_color);
    StoryScript_SetWaitFrames(vm, 15);
}
