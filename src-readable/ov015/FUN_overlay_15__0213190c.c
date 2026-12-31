// FUN_overlay_15__0213190c - readable. matched: src/ov015/FUN_overlay_15__0213190c.c
/* Encode ASCII or hex WEP key bytes and mode bits into the active profile. */
#define OV_SELF_0213190C
#include "psz_ov015_b.h"

void WifiPlayB_SetProfileWepKey(const unsigned char *str)
{
    int i;
    int len;

    AT1_MI_CpuFill8(g_WifiPlayB_NvramCtx + 1152, 0, 16);
    len = WifiPlayB_StrnlenU8(str, 32);

    switch (len) {
    case 0:
    case 10:
    case 26:
    case 32: {
        unsigned char *dst;
        g_WifiPlayB_NvramCtx[0x4e6] &= ~0xfc;
        dst = g_WifiPlayB_NvramCtx + 1152;
        for (i = 0; i < len; i += 2, dst++) {
            int hi = WifiPlayB_HexCharToNibble(str[i]);
            int lo = WifiPlayB_HexCharToNibble(str[i + 1]);
            *dst = OV_U8(((hi << 4) + lo));
        }
        break;
    }
    default:
        g_WifiPlayB_NvramCtx[0x4e6] = OV_U8(((g_WifiPlayB_NvramCtx[0x4e6] & ~0xfc) | 4));
        AT1_MI_CpuCopy8(str, g_WifiPlayB_NvramCtx + 1152, 16);
        break;
    }

    switch (len) {
    case 0:
        g_WifiPlayB_NvramCtx[0x4e6] &= ~3;
        break;
    case 5:
    case 10:
        g_WifiPlayB_NvramCtx[0x4e6] = OV_U8(((g_WifiPlayB_NvramCtx[0x4e6] & ~3) | 1));
        break;
    case 13:
    case 26:
        g_WifiPlayB_NvramCtx[0x4e6] = OV_U8(((g_WifiPlayB_NvramCtx[0x4e6] & ~3) | 2));
        break;
    default:
        g_WifiPlayB_NvramCtx[0x4e6] = OV_U8(((g_WifiPlayB_NvramCtx[0x4e6] & ~3) | 3));
        break;
    }
}
