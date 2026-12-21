// FUN_overlay_12__02129db0 - readable. matched: src/ov012/FUN_overlay_12__02129db0.c
/* Broadcast a trade-lobby exit control packet. */
#define OV_SELF_02129DB0
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendLobbyLeave(void) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = -1;
    message.opcode = 7;
    NetSession_SendPacket(&message);
}
