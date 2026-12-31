// FUN_overlay_27__0219aca0 - readable. matched: src/ov027/FUN_overlay_27__0219aca0.c
/* Deleting destructor for the Bat AI controller; releases all child states. */
#define OV_SELF_0219ACA0
#include "psz_ov027.h"

void *EnemyMakara_BatAiDelDtor(EnemyMakaraBatAi *ai)
{
    void *child;
    ai->vtable = g_EnemyMakara_BatAiVtable;
    child = ai->state_spawn;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_spawn = 0;
    }
    child = ai->state_swoop;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_swoop = 0;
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
    child = ai->state_hover;
    if (child) {
        if (child)
            OV027_VCALL4_RELEASE(child);
        ai->state_hover = 0;
    }
    StageStateHost_DtorB(ai);
    psz_delete(ai);
    return ai;
}
