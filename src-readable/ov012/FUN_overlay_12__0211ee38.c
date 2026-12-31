// FUN_overlay_12__0211ee38 - readable. matched: src/ov012/FUN_overlay_12__0211ee38.c
/* Compute the standard CRC-32 checksum over an input byte buffer. */
#define OV_SELF_0211EE38
#include "psz_ov012_a.h"

unsigned int CityFacA_VoucherCalcCrc32(unsigned int *table, const unsigned char *bytes, unsigned int count) {
    unsigned int crc = ~0U;
    while ((int)--count >= 0) {
        unsigned int high = crc >> 8;
        unsigned int idx = (unsigned char)crc ^ *bytes++;
        crc = table[1 + idx] ^ high;
    }
    return crc ^ ~0U;
}
