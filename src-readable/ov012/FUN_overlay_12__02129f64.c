// FUN_overlay_12__02129f64 - readable. matched: src/ov012/FUN_overlay_12__02129f64.c
/* Send a final trade-commit acknowledgment packet to the active partner. */
#define OV_SELF_02129F64
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendCommitAck(const unsigned char *self) {
    Message message;
    CityFacB_TradeNet_InitControlPacket(&message);
    message.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    message.subject = *OV012B_CS32PTR((self + 444));
    message.opcode = 8;
    NetSession_SendPacket(&message);
}
