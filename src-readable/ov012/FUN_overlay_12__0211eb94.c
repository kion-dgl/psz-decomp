// FUN_overlay_12__0211eb94 - readable. matched: src/ov012/FUN_overlay_12__0211eb94.c
/* Construct the voucher encoder and build its 256-entry CRC-32 table. */
#define OV_SELF_0211EB94
#include "psz_ov012_a.h"

#pragma always_inline on
static inline unsigned int crc_entry(unsigned int value) {
    int bit;
    for (bit = 0; bit < 8; bit++) {
        if (value & 1) value = (value >> 1) ^ 0xedb88320u;
        else value >>= 1;
    }
    return value;
}

void *CityFacA_VoucherEncoderCtor(unsigned int *p) {
    int i;
    unsigned int *out;
    p[0] = (unsigned int)g_CityFacA_VoucherEncVtbl;
    for (i = 0, out = p + 1; i < 256; i++, out++)
        *out = crc_entry(i);
    return p;
}
