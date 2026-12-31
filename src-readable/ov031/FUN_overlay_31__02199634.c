// FUN_overlay_31__02199634 - readable. matched: src/ov031/FUN_overlay_31__02199634.c
/* Destructor for the Blade actor; releases its aura handle and orb controller. */
#define OV_SELF_02199634
#include "psz_ov031.h"

void *BossMother_BladeDtor(BossMotherBladeActor *blade)
{
    blade->vtable = g_BossMother_BladeVtable;
    FieldHandleTable_ReleaseEntry(blade, blade->aura_handle);
    BossMother_OrbPartDtor(&blade->orb);
    StageActor_BaseDtorV5(blade);
    return blade;
}
