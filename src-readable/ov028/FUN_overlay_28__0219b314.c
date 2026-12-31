// FUN_overlay_28__0219b314 - readable. matched: src/ov028/FUN_overlay_28__0219b314.c
/* Destroy and deallocate the Izmaela AI controller and its eight states. */
#define OV_SELF_0219B314
#include "psz_ov028.h"

void *EnemyParu_IzmaelaAiDeletingDtor(EnemyParuIzmaelaAi *ai)
{
    void *sub_state;
    ai->vtable = g_EnemyParu_IzmaelaAiVtable;
    sub_state = ai->state_spawn;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_spawn = 0;
    }
    sub_state = ai->state_approach;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_approach = 0;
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
    sub_state = ai->state_backstep_orb;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_backstep_orb = 0;
    }
    sub_state = ai->state_ranged_shot;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_ranged_shot = 0;
    }
    sub_state = ai->state_strafe;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_strafe = 0;
    }
    sub_state = ai->state_idle;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_idle = 0;
    }
    StageStateHost_DtorB(ai);
    psz_delete(ai);
    return ai;
}
