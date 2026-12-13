// FUN_overlay_15__0212da74 - readable. matched: src/ov015/FUN_overlay_15__0212da74.c
/* Render a truncated ASCII string value on a manual settings row. */
#define OV_SELF_0212DA74
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_9
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsDrawStringRow(const unsigned char *source, int row)
{
    unsigned short text[17];
    int length, count, i, y;
    AT1_MI_CpuFill8(text, 0, 34);
    length = WifiPlayB_StrNLen(source, 32);
    count = (length <= 16) ? length : 16;
    for (i = 0; i < count; i++) {
        if (source[i] == ' ')
            text[i] = 0xe01d;
        else
            text[i] = source[i];
    }
    y = row * 29 + 2;
    if (length <= 16)
        y += 5;
    WifiPlayB_CanvasDrawGlyph(OV_VPTR_AT(g_WifiPlayA_ManualSettingsState[2], 20), 72, y, 2, 8, text, 1);
    if (length > 16) {
        AT1_MI_CpuFill8(text, 0, 34);
        length -= 16;
        for (i = 0; i < length; i++) {
            if (source[i + 16] == ' ')
                text[i] = 0xe01d;
            else
                text[i] = source[i + 16];
        }
        y += 12;
        WifiPlayB_CanvasDrawGlyph(OV_VPTR_AT(g_WifiPlayA_ManualSettingsState[2], 20), 72, y, 2, 8, text, 1);
    }
}
