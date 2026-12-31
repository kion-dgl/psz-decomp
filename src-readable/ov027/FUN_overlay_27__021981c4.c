// FUN_overlay_27__021981c4 - readable. matched: src/ov027/FUN_overlay_27__021981c4.c
/* Destructor for the Armadillo AI controller; releases all child states. */
#define OV_SELF_021981C4
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloAiDtor(EnemyMakaraArmadilloAi *ai)
{
    void *child;
    ai->vtable = g_EnemyMakara_ArmadilloAiVtable;
    child = ai->state_spawn;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_spawn = 0;
    }
    child = ai->state_death;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_death = 0;
    }
    child = ai->state_idle;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_idle = 0;
    }
    child = ai->state_wander;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_wander = 0;
    }
    child = ai->state_curl_up;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_curl_up = 0;
    }
    child = ai->state_uncurl;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_uncurl = 0;
    }
    child = ai->state_roll_charge;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_roll_charge = 0;
    }
    child = ai->state_bounce_roll;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_bounce_roll = 0;
    }
    child = ai->state_flinch;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_flinch = 0;
    }
    StageStateHost_DtorB(ai);
    return ai;
}
