// FUN_overlay_12__02129f04 - readable. matched: src/ov012/FUN_overlay_12__02129f04.c
/* Send a trade-ready timeout control packet to the active partner. */
#define OV_SELF_02129F04
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendTimeout(const unsigned char *self) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = *OV012B_CS32PTR((self + 444));
    message.opcode = 5;
    NetSession_SendPacket(&message);
}
