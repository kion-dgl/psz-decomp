// FUN_overlay_22__0219cc48 - readable. matched: src/ov022/FUN_overlay_22__0219cc48.c
/* Forward an incoming state packet into BossMech_ChaosSetState. */
#define OV_SELF_0219CC48
#include "psz_ov022.h"

void BossMech_ChaosApplyStatePacket(void *self, signed char *packet)
{
    BOSSMECH_CALL_THUMB_STATE(g_BossMech_ChaosSetStateThumb, self, packet[0], packet);
}
