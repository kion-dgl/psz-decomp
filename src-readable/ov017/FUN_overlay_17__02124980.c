// FUN_overlay_17__02124980 - readable. matched: src/ov017/FUN_overlay_17__02124980.c
/* Script command FadeOutMain(color): fade out the main screen to white (1) or black and wait 15 frames. */
#define OV_SELF_02124980
#include "psz_ov017.h"

void StoryCmd_FadeOutMain(void *vm)
{
    int color_sel = StoryScript_PopInt(vm);
    int fade_color = 2;

    if (color_sel == 1)
        fade_color = 1;
    ScreenFade_Start(1, 2, fade_color);
    StoryScript_SetWaitFrames(vm, 15);
}
