// FUN_overlay_15__0212bda0 - readable. matched: src/ov015/FUN_overlay_15__0212bda0.c
/* Position the blinking text-input caret sprite for the current length. */
#define OV_SELF_0212BDA0
#define OV015A_V_G_WIFIPLAYA_TEXTINPUTSTATE_3
#include "psz_ov015_a.h"

void WifiPlayA_TextInputUpdateCaret(void) {
    struct WifiPlayA_S_0212bda0_0212BDA0 *p = g_WifiPlayA_TextInputState;
    int code = p->code;
    int col = code & 0xF;
    int row = code >> 4;
    if ((unsigned int)code >= 0x20) {
        col = 0xF;
        row = 1;
    }
    *p->word = (*p->word & 0xfe00ff00U) | g_WifiPlayA_TextInputMaxLen[row] | ((g_WifiPlayA_TextInputTitleIds[col] & 0x1ffU) << 16);
}
