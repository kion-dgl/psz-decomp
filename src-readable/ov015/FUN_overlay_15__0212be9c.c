// FUN_overlay_15__0212be9c - readable. matched: src/ov015/FUN_overlay_15__0212be9c.c
/* Validate SSID/WEP length and hex format, then commit to config. */
#define OV_SELF_0212BE9C
#define OV015A_V_G_WIFIPLAYA_TEXTINPUTSTATE_1
#include "psz_ov015_a.h"

int WifiPlayA_TextInputValidateSave(void)
{
    int mode, kind, length, i;
    WifiPlayA_SceneGetSubModes(&mode, &kind);
    if (kind == 1) WifiPlayA_DialogOpen(53, -1, 0);
    WifiPlayA_SceneGetSubModes(&mode, &kind);
    if (mode == 0) {
        if (g_WifiPlayA_TextInputState[8]) return 1;
        return 0;
    }
    if (kind == 1 && !g_WifiPlayA_TextInputState[8]) return 0;
    length = WifiPlayB_StrNLen(g_WifiPlayA_TextInputState + 8, 32);
    switch (length) {
    case 0:
    case 5:
    case 13:
    case 16:
        return 1;
    case 10:
    case 26:
    case 32:
        for (i = 0; i < length; i++) {
            unsigned int c = (g_WifiPlayA_TextInputState + 8)[i];
            if (c >= '0' && c <= '9') continue;
            if (c >= 'A' && c <= 'F') continue;
            if (c >= 'a' && c <= 'f') continue;
            return 0;
        }
        return 1;
    default:
        return 0;
    }
}
