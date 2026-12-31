// FUN_overlay_21__021996fc - readable. matched: src/ov021/FUN_overlay_21__021996fc.c
/* Write packet type 4, word-scaled byte length, and opcode into a sync packet header. */
#define OV_SELF_021996FC
#include "psz_ov021.h"

void *BossOctoDiablo_PackSyncHeader(unsigned char *packet, unsigned char opcode, int byte_len)
{
    packet[2] = 4;
    packet[3] = 0;
    packet[0] = OV_U8(byte_len / 4);
    packet[8] = opcode;
    return packet;
}
