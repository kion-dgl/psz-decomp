// FUN_overlay_27__02199f48 - readable. matched: src/ov027/FUN_overlay_27__02199f48.c
/* Deleting destructor for the Mole AI controller; releases all child states. */
#define OV_SELF_02199F48
#include "psz_ov027.h"

void *EnemyMakara_MoleAiDelDtor(EnemyMakaraMoleAi *ai)
{
    void *child;
    ai->vtable = g_EnemyMakara_MoleAiVtable;
    child = ai->state_emerge;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_emerge = 0;
    }
    child = ai->state_burrow;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_burrow = 0;
    }
    child = ai->state_idle;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_idle = 0;
    }
    child = ai->state_chase;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_chase = 0;
    }
    child = ai->state_claw;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_claw = 0;
    }
    child = ai->state_rock;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_rock = 0;
    }
    child = ai->state_guard;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_guard = 0;
    }
    child = ai->state_flinch;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_flinch = 0;
    }
    child = ai->state_death;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_death = 0;
    }
    StageStateHost_DtorB(ai);
    psz_delete(ai);
    return ai;
}
