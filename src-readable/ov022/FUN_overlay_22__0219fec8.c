// FUN_overlay_22__0219fec8 - readable. matched: src/ov022/FUN_overlay_22__0219fec8.c
/* Release all three effect handles and the attack collider of a bolt projectile. */
#define OV_SELF_0219FEC8
#include "psz_ov022.h"

void BossMech_BoltProjDespawn(int *p,void *owner)
{
    if(owner) {
        FieldHandleTable_ReleaseEntry(owner,p[16]);
        FieldHandleTable_ReleaseEntry(owner,p[15]);
        FieldHandleTable_ReleaseEntry(owner,p[17]);
        ColliderPool_ReleaseSlot(owner,p[18]);
    }
}
