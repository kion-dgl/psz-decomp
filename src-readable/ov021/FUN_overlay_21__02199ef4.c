// FUN_overlay_21__02199ef4 - readable. matched: src/ov021/FUN_overlay_21__02199ef4.c
/* Tail-dispatch an AI command payload packet through the owning boss actor. */
#define OV_SELF_02199EF4
#include "psz_ov021.h"

void BossOctoDiablo_AiDispatchPayload(void **ai, const void *payload)
{
    OV021_TAIL_PAYLOAD(g_BossOctoDiablo_SendCmdPacketBSym, ai[1], payload);
}
