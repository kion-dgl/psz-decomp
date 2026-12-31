// FUN_overlay_22__021982c8 - readable. matched: src/ov022/FUN_overlay_22__021982c8.c
/* Forward an incoming state packet into BossMech_CoreSetState. */
#define OV_SELF_021982C8
#include "psz_ov022.h"

void BossMech_CoreApplyStatePacket(void *self, signed char *packet)
{
    BOSSMECH_CALL_THUMB_STATE(g_BossMech_CoreSetStateThumb, self, packet[0], packet);
}
