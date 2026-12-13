// FUN_overlay_28__0219a3bc - readable. matched: src/ov028/FUN_overlay_28__0219a3bc.c
/* Destroy the Bolix AI controller and release all six owned states. */
#define OV_SELF_0219A3BC
#include "psz_ov028.h"

void *EnemyParu_BolixAiDtor(EnemyParuBolixAi *ai)
{
    void *sub_state;
    ai->vtable = g_EnemyParu_BolixAiVtable;
    sub_state = ai->state_uncurl;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_uncurl = 0;
    }
    sub_state = ai->state_melee;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_melee = 0;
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
    sub_state = ai->state_idle;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_idle = 0;
    }
    sub_state = ai->state_charge;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_charge = 0;
    }
    StageStateHost_DtorB(ai);
    return ai;
}
