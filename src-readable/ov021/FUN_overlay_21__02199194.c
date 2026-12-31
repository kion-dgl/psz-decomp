// FUN_overlay_21__02199194 - readable. matched: src/ov021/FUN_overlay_21__02199194.c
/* Count how many of the four tentacle records are currently active and ready. */
#define OV_SELF_02199194
#include "psz_ov021.h"

int BossOctoDiablo_CountActiveTentacles(BossOctoTentacleMgr *mgr)
{
    int ready = 1;
    int idx;
    for (idx = 0; idx < 4; idx++)
        if (mgr->records[idx].owner != -1 && mgr->records[idx].ready == 0)
            ready = 0;
    return ready;
}
