// FUN_overlay_12__02129ddc - readable. matched: src/ov012/FUN_overlay_12__02129ddc.c
/* Send a trade invitation control packet to the selected player slot. */
#define OV_SELF_02129DDC
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendInvite(int value) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = value;
    message.opcode = 2;
    NetSession_SendPacket(&message);
}
