// FUN_overlay_28__02198a38 - readable. matched: src/ov028/FUN_overlay_28__02198a38.c
/* Destroy and deallocate the Pobomma AI controller and its eight states. */
#define OV_SELF_02198A38
#include "psz_ov028.h"

void *EnemyParu_PobommaAiDeletingDtor(EnemyParuPobommaAi *ai)
{
    void *sub_state;
    ai->vtable = g_EnemyParu_PobommaAiVtable;
    sub_state = ai->state_spawn;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_spawn = 0;
    }
    sub_state = ai->state_idle;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_idle = 0;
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
    sub_state = ai->state_bomb_throw;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_bomb_throw = 0;
    }
    sub_state = ai->state_melee;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_melee = 0;
    }
    sub_state = ai->state_hop_forward;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_hop_forward = 0;
    }
    sub_state = ai->state_turn_hop;
    if (sub_state) {
        if (sub_state)
            OV028_VCALL4_RELEASE(sub_state);
        ai->state_turn_hop = 0;
    }
    StageStateHost_DtorB(ai);
    psz_delete(ai);
    return ai;
}
