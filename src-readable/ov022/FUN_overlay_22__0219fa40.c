// FUN_overlay_22__0219fa40 - readable. matched: src/ov022/FUN_overlay_22__0219fa40.c
/* Release all three effect handles and the attack collider of an orb projectile. */
#define OV_SELF_0219FA40
#include "psz_ov022.h"

void BossMech_OrbProjDespawn(int *p,void *owner)
{
    if(owner) {
        FieldHandleTable_ReleaseEntry(owner,p[17]);
        FieldHandleTable_ReleaseEntry(owner,p[16]);
        FieldHandleTable_ReleaseEntry(owner,p[18]);
        ColliderPool_ReleaseSlot(owner,p[19]);
    }
}
