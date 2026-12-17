// FUN_overlay_20__02198674 - readable. matched: src/ov020/FUN_overlay_20__02198674.c
/* Populate packet type, word length, and opcode in a BossReyburn network packet. */
#define OV_SELF_02198674
#include "psz_ov020.h"

void *BossReyburn_PacketSetHeader(unsigned char *packet,unsigned char value,int amount) {
    packet[2]=4;
    packet[3]=0;
    packet[0]=amount/4;
    packet[8]=value;
    return packet;
}
