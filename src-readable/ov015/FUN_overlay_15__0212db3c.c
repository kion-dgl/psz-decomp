// FUN_overlay_15__0212db3c - readable. matched: src/ov015/FUN_overlay_15__0212db3c.c
/* Format and render an IPv4 address on a manual settings row. */
#define OV_SELF_0212DB3C
#define OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_10
#define OV015A_V_UPPER_SNPRINTF_1
#define OV015A_V_WIFIPLAYB_ASCIITOUTF16_1
#define OV015A_V_WIFIPLAYB_CANVASDRAWGLYPH_1
#include "psz_ov015_a.h"

void WifiPlayA_ManualSettingsDrawIpRow(unsigned char *address, int row) {
    unsigned short text[16];
    char ascii[16];
    Upper_Snprintf(ascii, 16, g_WifiPlayA_IpAddrFmt, address[0], address[1], address[2], address[3]);
    WifiPlayB_AsciiToUtf16(text, ascii, 16);
    WifiPlayB_CanvasDrawGlyph(OV_VPTR_AT(g_WifiPlayA_ManualSettingsState.mgr, 20), 95, 29 * row + 8, 2, 7, text, 1);
}
