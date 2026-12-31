// FUN_overlay_12__02124cf0 - readable. matched: src/ov012/FUN_overlay_12__02124cf0.c
/* Feed arbitrary bytes into the MD5 context, transforming full 64-byte blocks. */
#define OV_SELF_02124CF0
#define OV012A_V_CITYFACA_MD5TRANSFORM_1
#include "psz_ov012_a.h"

void CityFacA_Md5Update(struct CityFacA_MD5Ctx_02124CF0 *ctx, const unsigned char *data, int len) {
    unsigned int block[16];
    unsigned int *state;
    unsigned int idx;

    idx = (ctx->count_lo >> 3) & 0x3f;
    if (ctx->count_lo + ((unsigned int)len << 3) < ctx->count_lo)
        ctx->count_hi++;
    ctx->count_lo += (unsigned int)len << 3;
    ctx->count_hi += len >> 29;
    state = ctx->state;
    while (OV012A_IS_NZ(len--)) {
        ctx->buf[idx++] = *data++;
        if (idx == 64) {
            unsigned int i, j;
            for (i = 0, j = 0; i < 16; i++, j += 4) {
                block[i] = (unsigned int)ctx->buf[j] |
                           (((unsigned int)ctx->buf[j + 1] << 8) |
                            (((unsigned int)ctx->buf[j + 3] << 24) |
                             ((unsigned int)ctx->buf[j + 2] << 16)));
            }
            CityFacA_Md5Transform(ctx, state, block);
            idx = 0;
        }
    }
}
