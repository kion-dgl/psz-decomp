// FUN_overlay_22__0219f088 - readable. matched: src/ov022/FUN_overlay_22__0219f088.c
/* Invoke the member-function handler for a boss network packet opcode (0..5). */
#define OV_SELF_0219F088
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ActorDispatchPacket(BossMechNetDispatchObj *self,const signed char *packet) {
 int kind=packet[8]; BossMechNetHandlerFn action;
 if(kind<0 || kind>=6)return;
 action=g_BossMech_NetPacketTable[kind];
 if(!action)return;
 (self->*action)(packet);
}

#ifdef __cplusplus
}
#endif
