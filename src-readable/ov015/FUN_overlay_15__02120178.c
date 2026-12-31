// FUN_overlay_15__02120178 - readable. matched: src/ov015/FUN_overlay_15__02120178.c
/* Optionally RC4-encrypt an AOSS payload buffer and set header flags. */
#define OV_SELF_02120178
#include "psz_ov015_a.h"

void WifiPlayA_AossProtectPayload(int mode, unsigned short *dst, void *src, short *len_io, unsigned short *flag_out, int extra) {
    if (mode == 1) {
        *flag_out = 1;
        WifiPlayA_AossRc4Encrypt(src, dst + 2, *len_io, extra, dst + 1, OV_VPTR(((unsigned int)g_WifiPlayA_AossPeerMac)), 8);
        dst[0] = WifiPlayA_Htons(*len_io);
        *len_io += 4;
    } else
        WifiPlayA_MemCpy(dst, src, *len_io);
}
