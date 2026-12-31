// FUN_overlay_30__021997d4 - readable. matched: src/ov030/FUN_overlay_30__021997d4.c
/* Destroy the Phobos AI controller and release its seven child states. */
#define OV_SELF_021997D4
#include "psz_ov030.h"

void *EnemyShrine_PhobosAiDtor(EnemyShrinePhobosAi *ai)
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
    return ai;
}
