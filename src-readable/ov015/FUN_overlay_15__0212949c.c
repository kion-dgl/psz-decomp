// FUN_overlay_15__0212949c - readable. matched: src/ov015/FUN_overlay_15__0212949c.c
/* Cycle the options menu selection index up or down. */
#define OV_SELF_0212949C
#define OV015A_V_G_WIFIPLAYA_OPTIONSCURSORBOX_2
#define OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_4
#define OV015A_V_WIFIPLAYA_CURSORSHOWBOX_2
#include "psz_ov015_a.h"

void WifiPlayA_OptionsScreenMoveCursor(int direction) {
    if (direction == 1)
        g_WifiPlayA_OptionsState = FX_ModS32(g_WifiPlayA_OptionsState + 2, 3); else
            g_WifiPlayA_OptionsState = FX_ModS32(g_WifiPlayA_OptionsState + 1, 3);
    WifiPlayB_SoundPlaySe(8);
    WifiPlayA_CursorShowBox(
        g_WifiPlayA_OptionsCursorBox[g_WifiPlayA_OptionsState].a,
        g_WifiPlayA_OptionsCursorBox[g_WifiPlayA_OptionsState].c,
        g_WifiPlayA_OptionsCursorBox[g_WifiPlayA_OptionsState].b,
        g_WifiPlayA_OptionsCursorBox[g_WifiPlayA_OptionsState].d
    );
}
