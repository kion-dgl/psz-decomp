// FUN_overlay_27__0219827c - readable. matched: src/ov027/FUN_overlay_27__0219827c.c
/* Deleting destructor for the Armadillo AI controller; releases all child states. */
#define OV_SELF_0219827C
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloAiDelDtor(EnemyMakaraArmadilloAi *ai)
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
    psz_delete(ai);
    return ai;
}
