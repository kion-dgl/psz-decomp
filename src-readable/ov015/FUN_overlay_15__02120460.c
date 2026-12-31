// FUN_overlay_15__02120460 - readable. matched: src/ov015/FUN_overlay_15__02120460.c
/* Compute an 8-bit CRC checksum using the shared CRC-32 lookup table. */
#define OV_SELF_02120460
#include "psz_ov015_a.h"

unsigned int WifiPlayA_CalcCrc8(const void *data, int length) {
    return (unsigned char)(WifiPlayA_UpdateCrc32(-1u, data, length, 0, g_WifiPlayA_Crc32Table) ^ -1u);
}
