// FUN_overlay_21__0219b25c - readable. matched: src/ov021/FUN_overlay_21__0219b25c.c
/* Tail-query the world position of the tentacle's tracked target handle. */
#define OV_SELF_0219B25C
#include "psz_ov021.h"

int BossOctoDiablo_TentacleQueryTargetPos(int *tentacle, void *out_pos)
{
    return OV021_TAIL_QUERY(g_BossOctoDiablo_QueryActorPosThumbSym, tentacle[31], out_pos);
}
