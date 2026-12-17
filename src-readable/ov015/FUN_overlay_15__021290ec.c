// FUN_overlay_15__021290ec - readable. matched: src/ov015/FUN_overlay_15__021290ec.c
/* Load options menu backgrounds, user ID text, and button labels. */
#define OV_SELF_021290EC
#define OV015A_V_AT1_DC_FLUSHRANGE_2
#define OV015A_V_AT1_MI_CPUCOPY8_3
#define OV015A_V_GX_LOADBG2CHAR_1
#define OV015A_V_GX_LOADBG2SCR_1
#define OV015A_V_GX_LOADBGPLTT_1
#define OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_1
#define OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_1
#define OV015A_V_WIFIPLAYB_ASSETLOADDECOMPRESS_2
#include "psz_ov015_a.h"

void WifiPlayA_OptionsScreenLoadAssets(void) {
    WifiPlayA_S22_021290EC first = g_WifiPlayA_OptionsBgPathA;
    WifiPlayA_S23_021290EC second = g_WifiPlayA_OptionsBgPathB;
    WifiPlayA_Identity_021290EC identity;
    char *palette;
    int i;
    WifiPlayA_LoadAssetWithCallback(g_WifiPlayA_OptionsStrA, GX_LoadBG2Char);
    WifiPlayA_LoadAssetWithCallback(g_WifiPlayA_OptionsStrB, GX_LoadBG2Scr);
    g_WifiPlayA_OptionsState[1] = WifiPlayB_AssetLoadDecompress(WifiPlayA_ResolveLocalizedPath(second.s), 0, 4);
    palette = WifiPlayB_AssetLoadDecompress(WifiPlayA_ResolveLocalizedPath(first.s), 0, 4);
    DwcNvram_UnpackUserId(&identity);
    if (identity.id == 0) {
        char *src = palette + 192;
        char *dst = palette + 64;
        for (i = 0; i < 2; i++) {
            AT1_MI_CpuCopy8(src, dst, 32);
            src += 32;
            dst += 32;
        }
    }
    AT1_DC_FlushRange(palette, 512);
    GX_LoadBGPltt(palette, 0, 512);
    WifiPlayB_AssetRelease(palette);
    *OV015A_REG_BG0CNT_SUB = (*OV015A_REG_BG0CNT_SUB & ~3) | 3;
    *OV015A_REG_BG1CNT_SUB = (*OV015A_REG_BG1CNT_SUB & ~3) | 3;
    *OV015A_REG_BG1CNT_MAIN = (*OV015A_REG_BG1CNT_MAIN & ~3) | 3;
    *OV015A_REG_BG2CNT_MAIN = (*OV015A_REG_BG2CNT_MAIN & ~3) | 3;
}
