// FUN_overlay_15__0212659c - readable. matched: src/ov015/FUN_overlay_15__0212659c.c
/* Update the D-pad cursor sprite graphic and coordinates on the alpha keyboard. */
#define OV_SELF_0212659C
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_7
#define OV015A_V_WIFIPLAYB_SPRITEAPPLYCELL_1
#define OV015A_V_WIFIPLAYB_SPRITEGETOAM_1
#define OV015A_V_WIFIPLAYB_SPRITESETPALETTE_1
#define OV015A_V_WIFIPLAYB_SPRITESETPOS_2
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdUpdateCursor(void) {
    unsigned char *p=*g_WifiPlayA_AlphaKbdState;
    int graphic,index;
    switch(OV_S8_AT(p, 289)) {
        case 47:
        graphic=66;
        break;
        case 48:
        graphic=65;
        break;
        case 49:
        graphic=67;
        break;
        case 50:
        graphic=65;
        break;
        case 51:
        case 52:
        graphic=69;
        break;
        default:
        graphic=64;
        break;
    }
    WifiPlayB_SpriteApplyCell(0,graphic,WifiPlayB_SpriteGetOam(OV_VPTR_AT(p, 276),0));
    p=*g_WifiPlayA_AlphaKbdState;
    WifiPlayB_SpriteSetPalette(OV_VPTR_AT(p, 276),-1,2);
    p=*g_WifiPlayA_AlphaKbdState;
    index=OV_S8_AT(p, 289);
    WifiPlayB_SpriteSetPos(OV_VPTR_AT(p, 276),-1,g_WifiPlayA_AlphaKbdCursorX[index*2],g_WifiPlayA_AlphaKbdCursorY[index*2]);
}
