// FUN_overlay_31__0219a978 - readable. matched: src/ov031/FUN_overlay_31__0219a978.c
/* Dispatch an incoming Mother Core network packet via the member-function table. */
#define OV_SELF_0219A978
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossMother_CoreDispatchNetPkt(BossMotherCoreNetScope *core, const signed char *pkt)
{
    int kind = pkt[8];
    BossMotherCoreNetHandler handler;

    if (kind < 0 || kind >= 1)
        return;
    handler = g_BossMother_CoreNetDispatch[kind];
    if (!handler)
        return;
    (core->*handler)(pkt);
}
#ifdef __cplusplus
}
#endif
