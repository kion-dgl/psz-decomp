// FUN_overlay_28__02199788 - readable. matched: src/ov028/FUN_overlay_28__02199788.c
/* Destroy and deallocate the Frunaked AI controller and its eight states. */
#define OV_SELF_02199788
#include "psz_ov028.h"

void *EnemyParu_FrunakedAiDeletingDtor(EnemyParuFrunakedAi *ai)
{
    void *sub_state;
    ai->vtable = g_EnemyParu_FrunakedAiVtable;
    sub_state = ai->state_spawn;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_spawn = 0;
    }
    sub_state = ai->state_walk;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_walk = 0;
    }
    sub_state = ai->state_idle;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_idle = 0;
    }
    sub_state = ai->state_turn_wait;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_turn_wait = 0;
    }
    sub_state = ai->state_charge_attack;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_charge_attack = 0;
    }
    sub_state = ai->state_ranged_attack;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_ranged_attack = 0;
    }
    sub_state = ai->state_flinch;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_flinch = 0;
    }
    sub_state = ai->state_death;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_death = 0;
    }
    StageStateHost_DtorB(ai);
    psz_delete(ai);
    return ai;
}
