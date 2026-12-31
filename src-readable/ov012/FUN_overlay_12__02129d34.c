// FUN_overlay_12__02129d34 - readable. matched: src/ov012/FUN_overlay_12__02129d34.c
/* Broadcast a trade-lobby entry control packet from the local player. */
#define OV_SELF_02129D34
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendLobbyEnter(void) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = -1;
    message.opcode = 1;
    NetSession_SendPacket(&message);
}
