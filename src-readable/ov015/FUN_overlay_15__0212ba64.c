// FUN_overlay_15__0212ba64 - readable. matched: src/ov015/FUN_overlay_15__0212ba64.c
/* Process character, backspace, and submit keys on the text input screen. */
#define OV_SELF_0212BA64
#define OV015A_V_G_WIFIPLAYA_TEXTINPUTSTATE_2
#include "psz_ov015_a.h"

void WifiPlayA_TextInputHandleKey(void)
{
    int key=WifiPlayA_AlphaKbdGetChar();
    unsigned int *sprite;
    switch(key) {
    case 0:
        break;
    case 0x80:
        if((g_WifiPlayA_TextInputState.field_0)[0x29]) {
            WifiPlayB_SoundPlaySe(3);
            (g_WifiPlayA_TextInputState.field_0)[0x29]--;
            ((g_WifiPlayA_TextInputState.field_0)+8)[(g_WifiPlayA_TextInputState.field_0)[0x29]]=0;
            if((g_WifiPlayA_TextInputState.field_0)[0x29]==0)WifiPlayA_AlphaKbdSetModeFlagA(0);
            WifiPlayA_AlphaKbdSetModeFlagB(1);
        }
        break;
    case 0x82:
        WifiPlayB_SoundPlaySe(7);
        (g_WifiPlayA_TextInputState.field_0)[0x2a]=0;
        WifiPlayA_SceneSetNext(WifiPlayA_TextInputExit);
        return;
    case 0x83:
        if(WifiPlayA_TextInputValidateSave()) {
            WifiPlayB_SoundPlaySe(6);
            (g_WifiPlayA_TextInputState.field_0)[0x2a]=1;
        } else {
            (g_WifiPlayA_TextInputState.field_0)[0x2a]=2;
            WifiPlayB_SoundPlaySe(9);
        }
        sprite=*OV_PTR(unsigned int **, ((g_WifiPlayA_TextInputState.field_0)+4));
        *sprite=(*sprite&0xc1fffcff)|0x200;
        WifiPlayA_SceneSetNext(WifiPlayA_TextInputExit);
        return;
    case 0xe01d:
    default:
        if((g_WifiPlayA_TextInputState.field_0)[0x29]!=32) {
            WifiPlayB_SoundPlaySe(1);
            ((g_WifiPlayA_TextInputState.field_0)+8)[(g_WifiPlayA_TextInputState.field_0)[0x29]]=(unsigned char)key;
            (g_WifiPlayA_TextInputState.field_0)[0x29]++;
            WifiPlayA_AlphaKbdSetModeFlagA(1);
            if((g_WifiPlayA_TextInputState.field_0)[0x29]==32)WifiPlayA_AlphaKbdSetModeFlagB(0);
        }
        break;
    }
    WifiPlayA_TextInputDrawField();
    WifiPlayA_TextInputUpdateCaret();
}
