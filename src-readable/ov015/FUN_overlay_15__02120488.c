// FUN_overlay_15__02120488 - readable. matched: src/ov015/FUN_overlay_15__02120488.c
/* Update a running CRC-32 value over a byte buffer. */
#define OV_SELF_02120488
#include "psz_ov015_a.h"

unsigned int WifiPlayA_UpdateCrc32(unsigned int crc, const unsigned char *data, int count, int ready, unsigned int *table) {
    int i;
    if (!ready) WifiPlayA_InitCrc32Table(ready, table);
    for (i = 0; i < count; i++) crc = (crc >> 8) ^ table[(data[i] ^ crc) & 255];
    return crc;
}
