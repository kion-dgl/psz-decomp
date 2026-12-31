// FUN_overlay_23__02199e50 - readable. matched: src/ov023/FUN_overlay_23__02199e50.c
/* Populate Mother packet word count, type, and opcode fields. */
#define OV_SELF_02199E50
#include "psz_ov023.h"

void *EnemyTower_MotherFillPktMeta(unsigned char *packet,unsigned char value,int amount) {
    packet[2]=4;
    packet[3]=0;
    packet[0]=amount/4;
    packet[8]=value;
    return packet;
}
