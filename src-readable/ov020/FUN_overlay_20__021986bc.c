// FUN_overlay_20__021986bc - readable. matched: src/ov020/FUN_overlay_20__021986bc.c
/* Send a 12-byte network packet signaling a BossReyburn hit or phase event. */
#define OV_SELF_021986BC
#include "psz_ov020.h"

void BossReyburn_SendHitSyncPacket(unsigned int *p) {unsigned int event[3];BossReyburn_PacketInitBase(event);BossReyburn_PacketSetHeader(event,2,12);event[1]=p[3];NetSession_SendPacket(event);}
