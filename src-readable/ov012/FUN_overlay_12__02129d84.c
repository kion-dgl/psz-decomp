// FUN_overlay_12__02129d84 - readable. matched: src/ov012/FUN_overlay_12__02129d84.c
/* Broadcast a trade-lobby presence ping packet. */
#define OV_SELF_02129D84
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendPresencePing(void) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = -1;
    message.opcode = 10;
    NetSession_SendPacket(&message);
}
