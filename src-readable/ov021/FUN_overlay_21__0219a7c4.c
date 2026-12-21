// FUN_overlay_21__0219a7c4 - readable. matched: src/ov021/FUN_overlay_21__0219a7c4.c
/* Tail-query the world position of the AI host's currently tracked target handle. */
#define OV_SELF_0219A7C4
#include "psz_ov021.h"

int BossOctoDiablo_AiQueryTargetPos(int *ai, void *out_pos)
{
    return OV021_TAIL_QUERY(g_BossOctoDiablo_QueryActorPosThumbSym, ai[35], out_pos);
}
