// FUN_overlay_17__02124938 - readable. matched: src/ov017/FUN_overlay_17__02124938.c
/* Script command FadeOut(color): fade out both screens to white (1) or black (default) and wait 15 frames. */
#define OV_SELF_02124938
#include "psz_ov017.h"

void StoryCmd_FadeOut(void *vm)
{
    int color_sel = StoryScript_PopInt(vm);
    int fade_color = 2;

    if (color_sel == 1)
        fade_color = 1;
    ScreenFade_Start(0, 2, fade_color);
    StoryScript_SetWaitFrames(vm, 15);
}
