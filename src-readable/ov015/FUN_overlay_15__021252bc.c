// FUN_overlay_15__021252bc - readable. matched: src/ov015/FUN_overlay_15__021252bc.c
/* Apply language prefix substitution to a WFC utility asset path. */
#define OV_SELF_021252BC
#include "psz_ov015_a.h"

char *WifiPlayA_ResolveLocalizedPath(const unsigned char *name) {
    unsigned char mode;
    Upper5_StrNCpy(OV_PTR(char *, g_WifiPlayA_PathScratchBuf), OV_PTR(const char *, name), 63);
    if (name[5] == 120) return OV_PTR(char *, g_WifiPlayA_PathScratchBuf);
    mode = WifiPlayA_SceneGetCurrent();
    if (name[5] == 121 && mode) return OV_PTR(char *, g_WifiPlayA_PathScratchBuf);
    g_WifiPlayA_PathScratchBuf[5] = g_WifiPlayA_LangPrefixChars[mode];
    return OV_PTR(char *, g_WifiPlayA_PathScratchBuf);
}
