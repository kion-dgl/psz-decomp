// FUN_overlay_20__02198540 - readable. matched: src/ov020/FUN_overlay_20__02198540.c
/* Dispatch an incoming BossReyburn network packet through the member-function table. */
#define OV_SELF_02198540
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_DispatchNetPacket(BossReyburnNetScope *scope_obj, const signed char *packet)
{
    int opcode = packet[8];
    BossReyburnNetAction handler;
    if (opcode < 0 || opcode >= 3)
        return;
    handler = g_BossReyburn_NetDispatchTable[opcode];
    if (!handler)
        return;
    (scope_obj->*handler)(packet);
}

#ifdef __cplusplus
}
#endif
