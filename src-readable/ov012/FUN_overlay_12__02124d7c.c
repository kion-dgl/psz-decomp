// FUN_overlay_12__02124d7c - readable. matched: src/ov012/FUN_overlay_12__02124d7c.c
/* Append MD5 padding and bit length, finalize compression, and output 16-byte digest. */
#define OV_SELF_02124D7C
#include "psz_ov012_a.h"

void CityFacA_Md5Final(CityFacA_MD5Ctx_02124D7C *ctx, unsigned char *digest) {
    unsigned int block[16]; unsigned int idx;
    unsigned int pad_len; unsigned int i, j;
    block[14] = ctx->count[0];
    block[15] = ctx->count[1];
    idx = (ctx->count[0] >> 3) & 0x3f;
    pad_len = ((int)idx < 56) ? (56 - idx) : (120 - idx);
    CityFacA_Md5Update(ctx, g_CityFacA_Md5PadBytes, pad_len);
    for (i = 0, j = 0; i < 14; i++, j += 4)
        block[i] = ((unsigned int)ctx->buf[j]) | (((unsigned int)ctx->buf[j + 3] << 24) | ((unsigned int)ctx->buf[j + 2] << 16) | ((unsigned int)ctx->buf[j + 1] << 8));
    CityFacA_Md5Transform(ctx, ctx->state, block);
    for (i = 0, j = 0; i < 4; i++, j += 4) {
        digest[j] = (unsigned char)ctx->state[i];
        digest[j + 1] = (unsigned char)(ctx->state[i] >> 8);
        digest[j + 2] = (unsigned char)(ctx->state[i] >> 16);
        digest[j + 3] = (unsigned char)(ctx->state[i] >> 24);
    }
}
