// FUN_overlay_15__0212028c - readable. matched: src/ov015/FUN_overlay_15__0212028c.c
/* Generate a random seed, RC4-encrypt a buffer, and compute its CRC. */
#define OV_SELF_0212028C
#define OV015A_V_WIFIPLAYA_AOSSALLOC_1
#include "psz_ov015_a.h"

int WifiPlayA_AossRc4Encrypt(const void *src, void *dst, int len, unsigned char *crc_out, void *rnd_out, const void *key, int key_len) {
    unsigned short rnd;
    struct WifiPlayA_Rc4Ctx_0212028C ctx;

    *crc_out = WifiPlayA_CalcCrc8(src, len);
    ctx.sbox = WifiPlayA_AossAlloc(len);
    if (ctx.sbox == 0)
        return -1;
    rnd = WifiPlayA_AossNextRandom();
    WifiPlayA_MemCpy(rnd_out, &rnd, 2);
    WifiPlayA_MemCpy(OV_VPTR(g_WifiPlayA_AossRc4SaltA), rnd_out, 2);
    WifiPlayA_MemCpy(OV_VPTR(g_WifiPlayA_AossRc4SaltB), key, key_len);
    WifiPlayA_Rc4Init(&ctx, OV_PTR(const void *, g_WifiPlayA_AossRc4SaltA), key_len + 2, len);
    WifiPlayA_Rc4Crypt(&ctx, dst, src, len);
    WifiPlayA_AossFree(ctx.sbox);
    return 0;
}
