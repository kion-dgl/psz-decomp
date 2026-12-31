// FUN_overlay_27__0219b7dc - readable. matched: src/ov027/FUN_overlay_27__0219b7dc.c
/* Destructor for the Tiger AI controller; releases all child states. */
#define OV_SELF_0219B7DC
#include "psz_ov027.h"

void *EnemyMakara_TigerAiDtor(EnemyMakaraTigerAi *ai)
{
    void *child;
    ai->vtable = g_EnemyMakara_TigerAiVtable;
    child = ai->state_spawn;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_spawn = 0;
    }
    child = ai->state_prowl;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_prowl = 0;
    }
    child = ai->state_strafe;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_strafe = 0;
    }
    child = ai->state_idle;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_idle = 0;
    }
    child = ai->state_lunge;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_lunge = 0;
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
    return ai;
}
