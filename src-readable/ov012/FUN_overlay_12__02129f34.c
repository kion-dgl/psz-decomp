// FUN_overlay_12__02129f34 - readable. matched: src/ov012/FUN_overlay_12__02129f34.c
/* Send a local trade-ready confirmation packet to the active partner. */
#define OV_SELF_02129F34
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendReady(const unsigned char *self) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = *OV012B_CS32PTR((self + 444));
    message.opcode = 6;
    NetSession_SendPacket(&message);
}
