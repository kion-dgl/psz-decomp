// FUN_overlay_29__021997d8 - readable. matched: src/ov029/FUN_overlay_29__021997d8.c
/* Deleting destructor for the Korse AI controller. */
#define OV_SELF_021997D8
#include "psz_ov029.h"

void *EnemyArca_KorseAiDelDtor(EnemyArcaKorseAi *ai)
{
    void *child;
    ai->vtable = OV029_PTR_VPTR(g_EnemyArca_KorseAiVt);
    child = ai->state_spawn;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_spawn = 0;
    }
    child = ai->state_strafe;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_strafe = 0;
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
    child = ai->state_panic;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_panic = 0;
    }
    child = ai->state_shoot;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_shoot = 0;
    }
    child = ai->state_aim;
    if (child) {
        if (child)
            OV029_VCALL4_RELEASE(child);
        ai->state_aim = 0;
    }
    StageStateHost_DtorB(ai);
    psz_delete(ai);
    return ai;
}
