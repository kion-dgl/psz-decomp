// FUN_overlay_31__0219965c - readable. matched: src/ov031/FUN_overlay_31__0219965c.c
/* Deleting destructor for the Blade actor. */
#define OV_SELF_0219965C
#include "psz_ov031.h"

void *BossMother_BladeDelDtor(BossMotherBladeActor *blade)
{
    blade->vtable = g_BossMother_BladeVtable;
    FieldHandleTable_ReleaseEntry(blade, blade->aura_handle);
    BossMother_OrbPartDtor(&blade->orb);
    StageActor_BaseDtorV5(blade);
    psz_delete(blade);
    return blade;
}
