// FUN_overlay_15__021204f8 - readable. matched: src/ov015/FUN_overlay_15__021204f8.c
/* Apply multi-round Feistel/half-swap scrambling to an AOSS payload. */
#define OV_SELF_021204F8
#define OV015A_V_WIFIPLAYA_AOSSALLOC_1
#include "psz_ov015_a.h"

int WifiPlayA_AossScrambleBuffer(void *data, int len, const void *key, int key_len) {
    int i;
    void *buf2;
    void *buf1 = WifiPlayA_AossAlloc(len / 2);

    if (buf1 == 0)
        return -1;
    buf2 = WifiPlayA_AossAlloc(len);
    if (buf2 == 0) {
        WifiPlayA_AossFree(buf1);
        return -1;
    }
    for (i = 0; i < 2; i++) {
        WifiPlayA_AossXorHalfKey(i, buf1, len, key, key_len);
        WifiPlayA_AossInterleaveHalves(buf1, data, len);
        WifiPlayA_AossSwapHalves(data, len, buf2);
    }
    WifiPlayA_AossFree(buf1);
    WifiPlayA_AossFree(buf2);
    return 0;
}
