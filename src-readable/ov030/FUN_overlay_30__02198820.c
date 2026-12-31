// FUN_overlay_30__02198820 - readable. matched: src/ov030/FUN_overlay_30__02198820.c
/* Deleting destructor for the Eulid AI controller. */
#define OV_SELF_02198820
#include "psz_ov030.h"

void *EnemyShrine_EulidAiDelDtor(EnemyShrineSimpleAi *ai)
{
    void *state;
    ai->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidAiVtable);
    state = ai->attack_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->attack_state = 0;
    }
    state = ai->move_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->move_state = 0;
    }
    state = ai->idle_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->idle_state = 0;
    }
    state = ai->death_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->death_state = 0;
    }
    state = ai->flinch_state;
    if (state) {
        if (state)
            OV030_VCALL4_RELEASE(state);
        ai->flinch_state = 0;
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
