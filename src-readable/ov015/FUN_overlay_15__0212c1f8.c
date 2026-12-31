// FUN_overlay_15__0212c1f8 - readable. matched: src/ov015/FUN_overlay_15__0212c1f8.c
/* Process digit, backspace, and submit keys on the IP input screen. */
#define OV_SELF_0212C1F8
#define OV015A_V_G_WIFIPLAYA_IPINPUTSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_IpInputHandleKey(void)
{
    int key = WifiPlayA_NumKbdGetChar();
    unsigned char *owner, *field;
    unsigned int *sprite;
    int offset;
    switch (key) {
    case 0:
        return;
    case 0x10:
        if ((g_WifiPlayA_IpInputState.field_0)[0x14] || (g_WifiPlayA_IpInputState.field_0)[10]) {
            WifiPlayB_SoundPlaySe(3);
            owner = (g_WifiPlayA_IpInputState.field_0);
            if ((owner + 8)[owner[0x14] * 3 + 2] == 0)
                owner[0x14]--;
            owner = (g_WifiPlayA_IpInputState.field_0);
            AT1_MI_CpuFill8(owner + 8 + owner[0x14] * 3, 0, 3);
            if ((g_WifiPlayA_IpInputState.field_0)[0x14] == 0 && (g_WifiPlayA_IpInputState.field_0)[10] == 0)
                WifiPlayA_NumKbdSetModeFlagA(0);
            WifiPlayA_NumKbdSetModeFlagB(1);
            WifiPlayA_NumKbdSetModeFlagC(0);
        }
        break;
    case 0x11:
        owner = (g_WifiPlayA_IpInputState.field_0);
        if (owner[0x14] < 3 && (owner + 8)[owner[0x14] * 3 + 2]) {
            WifiPlayB_SoundPlaySe(1);
            (g_WifiPlayA_IpInputState.field_0)[0x14]++;
            WifiPlayA_NumKbdSetModeFlagC(0);
        }
        break;
    case 0x12:
        (g_WifiPlayA_IpInputState.field_0)[0x15] = 0;
        WifiPlayB_SoundPlaySe(7);
        WifiPlayA_SceneSetNext(WifiPlayA_IpInputExit);
        return;
    case 0x13:
        if (WifiPlayA_IpInputValidateSave()) {
            WifiPlayB_SoundPlaySe(6);
            (g_WifiPlayA_IpInputState.field_0)[0x15] = 1;
        } else {
            (g_WifiPlayA_IpInputState.field_0)[0x15] = 2;
            WifiPlayB_SoundPlaySe(9);
        }
        (g_WifiPlayA_IpInputState.field_0)[0x14] = 3;
        sprite = *OV_PTR(unsigned int **, ((g_WifiPlayA_IpInputState.field_0) + 4));
        *sprite = (*sprite & 0xc1fffcff) | 0x200;
        WifiPlayA_IpInputUpdateCaret();
        WifiPlayA_IpInputNormalizeZeros();
        WifiPlayA_SceneSetNext(WifiPlayA_IpInputExit);
        return;
    default:
        if ((g_WifiPlayA_IpInputState.field_0)[0x14] != 3 || !WifiPlayA_IpInputCheckOctetLimit(26)) {
            WifiPlayB_SoundPlaySe(1);
            owner = (g_WifiPlayA_IpInputState.field_0);
            field = owner + 8;
            offset = owner[0x14] * 3;
            if (field[offset + 2] == 0)
                field[offset + 2] = (unsigned char)key; else if (field[offset + 1] == 0) {
                field[offset + 1] = field[offset + 2];
                field[offset + 2] = (unsigned char)key;
                if (WifiPlayA_IpInputCheckOctetLimit(26)) {
                    if ((g_WifiPlayA_IpInputState.field_0)[0x14] < 3) {
                        (g_WifiPlayA_IpInputState.field_0)[0x14]++;
                    }
                }
            } else {
                field[offset] = field[offset + 1];
                field[offset + 1] = field[offset + 2];
                field[offset + 2] = (unsigned char)key;
                if ((g_WifiPlayA_IpInputState.field_0)[0x14] < 3) {
                    (g_WifiPlayA_IpInputState.field_0)[0x14]++;
                }
            }
            WifiPlayA_NumKbdSetModeFlagA(1);
            if ((g_WifiPlayA_IpInputState.field_0)[0x14] < 3)
                WifiPlayA_NumKbdSetModeFlagC(1); else
                    WifiPlayA_NumKbdSetModeFlagC(0);
            if ((g_WifiPlayA_IpInputState.field_0)[0x14] == 3 && WifiPlayA_IpInputCheckOctetLimit(26))
                WifiPlayA_NumKbdSetModeFlagB(0);
        }
        break;
    }
    WifiPlayA_IpInputDrawOctets();
    WifiPlayA_IpInputUpdateCaret();
}
