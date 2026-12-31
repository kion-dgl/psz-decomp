// FUN_overlay_15__0212bd0c - readable. matched: src/ov015/FUN_overlay_15__0212bd0c.c
/* Render the current SSID or WEP key text string onto the entry box. */
#define OV_SELF_0212BD0C
#define OV015A_V_G_WIFIPLAYA_TEXTINPUTSTATE_1
#define OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_1
#include "psz_ov015_a.h"

void WifiPlayA_TextInputDrawField(void) {
    unsigned short rect[4] = {0, 0, 0, 0};
    unsigned short ch[2];
    int col, i;
    unsigned char *owner;
    rect[1] = 0x20;
    rect[2] = 0x0e;
    rect[3] = 0x10;
    WifiPlayB_CanvasInvokeVfunc(*OV_PTR(void **, g_WifiPlayA_TextInputState), 0);
    ch[1] = 0;
    for (i = 0, col = 0; i < 32; i++, col++) {
        if (i == 16) {
            rect[1] = 0x31;
            col = 0;
        }
        owner = g_WifiPlayA_TextInputState;
        if (owner[8 + i] == 0x20)
            ch[0] = 0xe01d; else
                ch[0] = owner[8 + i];
        rect[0] = g_WifiPlayA_TextInputTitleIds[col];
        WifiPlayB_CanvasDrawWrapped(*OV_PTR(void **, owner), rect[0], rect[1], rect[2], rect[3], 2, 1152, ch);
    }
    WifiPlayB_CanvasFlush(*OV_PTR(void **, g_WifiPlayA_TextInputState));
}
