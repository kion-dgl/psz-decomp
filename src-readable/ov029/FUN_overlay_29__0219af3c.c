// FUN_overlay_29__0219af3c - readable. matched: src/ov029/FUN_overlay_29__0219af3c.c
/* Destruct the Arkzein AI controller and release all nine state objects. */
#define OV_SELF_0219AF3C
#include "psz_ov029.h"

void *EnemyArca_ArkzeinAiDtor(EnemyArcaArkzeinAi *ai)
{
    void *child;
    ai->vtable = OV029_PTR_VPTR(g_EnemyArca_ArkzeinAiVt);
    child = ai->state_spawn;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_spawn = 0;
    }
    child = ai->state_flinch;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_flinch = 0;
    }
    child = ai->state_death;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_death = 0;
    }
    child = ai->state_rear_attack;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_rear_attack = 0;
    }
    child = ai->state_orb_shot;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_orb_shot = 0;
    }
    child = ai->state_charge;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_charge = 0;
    }
    child = ai->state_missile;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_missile = 0;
    }
    child = ai->state_idle;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_idle = 0;
    }
    child = ai->state_approach;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_approach = 0;
    }
    StageStateHost_DtorB(ai);
    return ai;
}
