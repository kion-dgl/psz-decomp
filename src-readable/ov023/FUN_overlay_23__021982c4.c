// FUN_overlay_23__021982c4 - readable. matched: src/ov023/FUN_overlay_23__021982c4.c
/* Destroy the Rappy AI state host and free its memory. */
#define OV_SELF_021982C4
#include "psz_ov023.h"

void *EnemyTower_RappyAiDeletingDtor(void **ai_host)
{
    void *state_obj;

    ai_host[0] = OV_VPTR(g_EnemyTower_RappyAiVtable);
    state_obj = ai_host[19];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[19] = 0;
    }
    state_obj = ai_host[18];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[18] = 0;
    }
    state_obj = ai_host[17];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[17] = 0;
    }
    state_obj = ai_host[20];
    if (state_obj) {
        if (state_obj)
            OV023_VCALL4_RELEASE(state_obj);
        ai_host[20] = 0;
    }
    StageStateHost_DtorB(ai_host);
    psz_delete(ai_host);
    return ai_host;
}
