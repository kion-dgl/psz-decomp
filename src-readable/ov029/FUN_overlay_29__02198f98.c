// FUN_overlay_29__02198f98 - readable. matched: src/ov029/FUN_overlay_29__02198f98.c
/* Deleting destructor for the Finjer AI controller. */
#define OV_SELF_02198F98
#include "psz_ov029.h"

void *EnemyArca_FinjerAiDelDtor(EnemyArcaFinjerAi *ai)
{
    void *child;
    ai->vtable = OV029_PTR_VPTR(g_EnemyArca_FinjerAiVt);
    child = ai->state_orbit;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_orbit = 0;
    }
    child = ai->state_attack;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_attack = 0;
    }
    child = ai->state_charge;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_charge = 0;
    }
    child = ai->state_idle;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_idle = 0;
    }
    child = ai->state_death;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_death = 0;
    }
    child = ai->state_flinch;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_flinch = 0;
    }
    child = ai->state_spawn;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_spawn = 0;
    }
    StageStateHost_DtorB(ai);
    psz_delete(ai);
    return ai;
}
