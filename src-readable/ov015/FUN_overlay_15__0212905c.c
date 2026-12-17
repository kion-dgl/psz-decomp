// FUN_overlay_15__0212905c - readable. matched: src/ov015/FUN_overlay_15__0212905c.c
/* Initialize the WFC options menu screen, sprites, and cursor. */
#define OV_SELF_0212905C
#define OV015A_V_WIFIPLAYB_SPRITEGETCELLBASE_1
#include "psz_ov015_a.h"

void WifiPlayA_OptionsScreenEnter(void) {
    unsigned int *sprite, index;
    g_WifiPlayA_OptionsState.flag = 0;
    WifiPlayA_OptionsScreenLoadAssets();
    WifiPlayA_LoadSubBgScreen(16);
    WifiPlayB_StepHeaderLoad(3);
    WifiPlayA_DialogOpen(57, -1, 0);
    sprite = WifiPlayB_SpriteGetCellBase(0, 91);
    g_WifiPlayA_OptionsState.sprite = sprite;
    *sprite = (*sprite & 0xfe00ff00u) | 0x00e00084;
    sprite = g_WifiPlayA_OptionsState.sprite;
    (OV_PTR(unsigned short *, sprite))[2] = ((OV_PTR(unsigned short *, sprite))[2] & ~0xc00) | 0xc00;
    index = g_WifiPlayA_OptionsState.idx;
    WifiPlayA_CursorShowBox(
        g_WifiPlayA_OptionsCursorBox[index].v,
        g_WifiPlayA_OptionsCursorTop[index].v,
        g_WifiPlayA_OptionsCursorRight[index].v,
        g_WifiPlayA_OptionsCursorBottom[index].v);
    WifiPlayA_SceneSetNext(WifiPlayA_OptionsScreenCleanup);
}
