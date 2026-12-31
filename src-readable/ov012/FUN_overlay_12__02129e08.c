// FUN_overlay_12__02129e08 - readable. matched: src/ov012/FUN_overlay_12__02129e08.c
/* Send a busy/reject control packet to a trade requester. */
#define OV_SELF_02129E08
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendBusyReject(int value) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = value;
    message.opcode = 11;
    NetSession_SendPacket(&message);
}
