// FUN_overlay_21__021996ec - readable. matched: src/ov021/FUN_overlay_21__021996ec.c
/* Initialize the four-byte packet header prefix with protocol version 1. */
#define OV_SELF_021996EC
#include "psz_ov021.h"

void BossOctoDiablo_InitPacketHeader(char *packet)
{
    packet[0] = 1;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0;
}
