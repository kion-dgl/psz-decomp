// FUN_overlay_15__0212b864 - readable. matched: src/ov015/FUN_overlay_15__0212b864.c
/* Allocate text-entry screen state and spawn the alpha keyboard. */
#define OV_SELF_0212B864
#define OV015A_V_WIFIPLAYB_HEAPALLOC_1
#include "psz_ov015_a.h"

void WifiPlayA_TextInputInit(void) {
    int mode, kind;
    WifiPlayA_Pair2_0212B864 messages = g_WifiPlayA_TextInputConfig;
    g_WifiPlayA_TextInputState = WifiPlayB_HeapAlloc(44, 4);
    WifiPlayA_SceneGetSubModes(&mode, &kind);
    if (mode == 0) {
        WifiPlayB_NvramReadUserId(g_WifiPlayA_TextInputState + 8);
        g_WifiPlayA_TextInputState[0x29] = WifiPlayB_StrNLen(g_WifiPlayA_TextInputState + 8, 32);
    }
    WifiPlayA_TextInputScreenEnter();
    WifiPlayA_LoadSubBgScreen(mode + 9);
    if (kind == 1) WifiPlayA_DialogOpen(53, -1, 0);
    else WifiPlayA_DialogOpen(messages.b[mode], -1, 0);
    WifiPlayA_ShowStepBanner(2);
    *OV_PTR(void **, g_WifiPlayA_TextInputState) = WifiPlayB_CanvasGetShared(0, 0);
    OV_VPTR_AT(g_WifiPlayA_TextInputState, 4) = WifiPlayB_SpriteGetCellBase(0, 62);
    *OV_PTR(unsigned short *, (*OV_PTR(char **, (g_WifiPlayA_TextInputState + 4)) + 4)) = (*OV_PTR(unsigned short *, (*OV_PTR(char **, (g_WifiPlayA_TextInputState + 4)) + 4)) & ~0x0c00) | 0xc00;
    WifiPlayA_TextInputUpdateCaret();
    WifiPlayA_TextInputDrawField();
    WifiPlayA_SceneSetNext(WifiPlayA_TextInputCleanup);
}
