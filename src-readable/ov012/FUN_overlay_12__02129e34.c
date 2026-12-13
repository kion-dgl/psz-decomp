// FUN_overlay_12__02129e34 - readable. matched: src/ov012/FUN_overlay_12__02129e34.c
/* Send a 24-byte trade offer update packet for one staged item slot. */
#define OV_SELF_02129E34
#include "psz_ov012_b.h"

void CityFacB_TradeNet_SendOfferSlot(const char *self, int index) {
    Message pkt;
    NetPacket_InitHeader(&pkt);
    pkt.sender = -1;
    pkt.subject = -1;
    pkt.index = -1;
    NetPacket_SetMeta(&pkt, 9, 0, 24);
    pkt.sender = G8NetMode_GetLocalSlot(OV012B_SYM_VPTR(g_Arm9_NetSessionCtx));
    pkt.subject = *OV012B_CS32PTR((self + 444));
    pkt.index = index;
    pkt.bytes = *OV_PTR(const Four *, (self + index * 20 + 112));
    pkt.triple = *OV_PTR(const Triple *, (self + index * 20 + 116));
    NetSession_SendPacket(&pkt);
}
