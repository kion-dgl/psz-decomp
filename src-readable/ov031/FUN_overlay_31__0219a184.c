// FUN_overlay_31__0219a184 - readable. matched: src/ov031/FUN_overlay_31__0219a184.c
/* Dispatch an incoming Blade network packet via the member-function pointer table. */
#define OV_SELF_0219A184
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossMother_BladeDispatchNetPkt(BossMotherBladeNetScope *blade, const signed char *pkt)
{
    int kind = pkt[8];
    BossMotherBladeNetHandler handler;

    if (kind < 0 || kind >= 1)
        return;
    handler = g_BossMother_BladeNetDispatch[kind];
    if (!handler)
        return;
    (blade->*handler)(pkt);
}
#ifdef __cplusplus
}
#endif
