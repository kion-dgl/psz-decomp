// FUN_overlay_30__02199868 - readable. matched: src/ov030/FUN_overlay_30__02199868.c
/* Deleting destructor for the Phobos AI controller. */
#define OV_SELF_02199868
#include "psz_ov030.h"

void *EnemyShrine_PhobosAiDelDtor(EnemyShrinePhobosAi *ai)
{
    void *state;
    ai->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosAiVtable);
    state = ai->approach_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->approach_state = 0;
    }
    state = ai->dash_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->dash_state = 0;
    }
    state = ai->throw_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->throw_state = 0;
    }
    state = ai->bash_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->bash_state = 0;
    }
    state = ai->slash_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->slash_state = 0;
    }
    state = ai->death_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->death_state = 0;
    }
    state = ai->spawn_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->spawn_state = 0;
    }
    StageStateHost_DtorB(ai);
    psz_delete(ai);
    return ai;
}
