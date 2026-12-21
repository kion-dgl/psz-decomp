// FUN_overlay_15__0212be2c - readable. matched: src/ov015/FUN_overlay_15__0212be2c.c
/* Transition away once the text-input fade completes. */
#define OV_SELF_0212BE2C
#define OV015A_V_G_WIFIPLAYA_TEXTINPUTCONFIG_1
#define OV015A_V_WIFIPLAYA_SCENESETNEXT_2
#include "psz_ov015_a.h"

void WifiPlayA_TextInputCheckDone(void) {
    struct WifiPlayA_CbPair_0212BE2C cbs = g_WifiPlayA_TextInputConfig.cbs;
    int idx;

    if (WifiPlayB_PopupIsActive() == 0) {
        char *p = g_WifiPlayA_TextInputState;
        if ((unsigned char)p[0x2a] == 0) {
            *OV015A_U32P_AT(p, 4) &= 0xc1fffcffu;
            WifiPlayA_SceneSetNext(OV_PTR(const void *, g_WifiPlayA_TextInputSceneA));
            return;
        }
        WifiPlayA_SceneGetSubModes(&idx, 0);
        cbs.fn[idx](g_WifiPlayA_TextInputState + 8);
        WifiPlayA_SceneSetNext(OV_PTR(const void *, g_WifiPlayA_TextInputSceneB));
    }
}
