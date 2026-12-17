// FUN_overlay_12__02129ed4 - readable. matched: src/ov012/FUN_overlay_12__02129ed4.c
/* Send a trade-session cancel control packet to the active partner. */
#define OV_SELF_02129ED4
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendCancel(const unsigned char *self) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = *OV012B_CS32PTR((self + 444));
    message.opcode = 4;
    NetSession_SendPacket(&message);
}
