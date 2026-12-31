// FUN_overlay_15__02135c5c - readable. matched: src/ov015/FUN_overlay_15__02135c5c.c
/* Initialize brightness blend and schedule a screen fade task if idle. */
#define OV_SELF_02135C5C
#include "psz_ov015_b.h"

int WifiPlayB_StartScreenFade(int mode, int screen, int value, unsigned short duration) {
    WifiPlayB_02135C5C_Modes modes = g_WifiPlayB_FadeModeTable.modes;
    WifiPlayB_02135C5C_Fade *fade;
    if (screen == 1) fade = (WifiPlayB_02135C5C_Fade *)g_WifiPlayB_FadeCtx;
    else fade = (WifiPlayB_02135C5C_Fade *)(g_WifiPlayB_FadeCtx + 12);
    if (fade->active) return 0;
    if (screen == 1) G2x_ChangeBlendBrightness(OV015B_SUB_BLDCNT_VPTR, value, modes.value[mode]);
    else G2x_ChangeBlendBrightness(OV015B_MAIN_BLDCNT_VPTR, value, modes.value[mode]);
    fade->task = WifiPlayB_SpawnTask(1, WifiPlayB_FadeStepTask, fade, 200);
    fade->elapsed = 0;
    fade->mode = mode;
    fade->duration = duration;
    fade->active = 1;
    return 1;
}
