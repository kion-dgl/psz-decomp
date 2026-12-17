// FUN_overlay_23__02198264 - readable. matched: src/ov023/FUN_overlay_23__02198264.c
/* Release the 4 Rappy AI state objects and run the state-host destructor. */
#define OV_SELF_02198264
#include "psz_ov023.h"

void *EnemyTower_RappyAiDtor(void **ai_host)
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
    return ai_host;
}
