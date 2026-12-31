// FUN_overlay_22__0219f14c - readable. matched: src/ov022/FUN_overlay_22__0219f14c.c
/* Set the packet word length, category 4, and boss opcode byte on a net packet. */
#define OV_SELF_0219F14C
#include "psz_ov022.h"

void *BossMech_NetPacketSetMeta(unsigned char *packet,unsigned char value,int amount) {
    packet[2]=4;
    packet[3]=0;
    packet[0]=amount/4;
    packet[8]=value;
    return packet;
}
