// FUN_overlay_22__0219f054 - readable. matched: src/ov022/FUN_overlay_22__0219f054.c
/* Dispatch an incoming boss network packet on non-host clients. */
#define OV_SELF_0219F054
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ActorOnNetPacket(void *self, void *packet) {
    int local = OV_BOOL_TEST(GameConfig_GetMode(g_GameLinkConfig) == 1 && GameConfig_IsLocalPlayerContext(g_GameLinkConfig) == 1);
    if (!local)
        BossMech_ActorDispatchPacket(self, packet);
}

#ifdef __cplusplus
}
#endif
