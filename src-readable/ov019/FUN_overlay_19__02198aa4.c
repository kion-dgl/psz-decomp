// FUN_overlay_19__02198aa4 - readable. matched: src/ov019/FUN_overlay_19__02198aa4.c
/* Dispatch an incoming Dark Falz network packet (kind 0 or 1) via the member-pointer handler table. */
#define OV_SELF_02198AA4
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
void BossDarkFalz_DispatchNetPacket(BossDarkFalzPacketTarget *actor, const signed char *packet)
{
    int pkt_kind = packet[8];
    BossDarkFalzPacketHandler handler;

    if (pkt_kind < 0 || pkt_kind >= 2)
        return;
    handler = g_BossDarkFalz_PacketHandlerTable[pkt_kind];
    if (!handler)
        return;
    (actor->*handler)(packet);
}
}
#endif
