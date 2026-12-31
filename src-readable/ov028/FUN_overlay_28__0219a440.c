// FUN_overlay_28__0219a440 - readable. matched: src/ov028/FUN_overlay_28__0219a440.c
/* Destroy and deallocate the Bolix AI controller and its six states. */
#define OV_SELF_0219A440
#include "psz_ov028.h"

void *EnemyParu_BolixAiDeletingDtor(EnemyParuBolixAi *ai)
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
    psz_delete(ai);
    return ai;
}
