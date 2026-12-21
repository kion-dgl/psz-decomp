// FUN_overlay_22__0219b354 - readable. matched: src/ov022/FUN_overlay_22__0219b354.c
/* Forward an incoming state packet into BossMech_MobiusSetState. */
#define OV_SELF_0219B354
#include "psz_ov022.h"

void BossMech_MobiusApplyStatePacket(void *self, signed char *packet)
{
    BOSSMECH_CALL_THUMB_STATE(g_BossMech_MobiusSetStateThumb, self, packet[0], packet);
}
