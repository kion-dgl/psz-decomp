// FUN_overlay_19__0219a7b4 - readable. matched: src/ov019/FUN_overlay_19__0219a7b4.c
/* Spawn and position trail visual effect 1, marking the sub-object done once the effect finishes. */
#define OV_SELF_0219A7B4
#include "psz_ov019.h"

void BossDarkFalz_TrailFxUpdate(int *trail_fx, void *actor)
{
    char *fx_node;

    if (trail_fx[12] == -1)
        trail_fx[12] = FieldPropMgr_SpawnActor(actor, 1, 0, 0);
    fx_node = OV_CPTR(HandleTable_ResolveObject(actor, trail_fx[12]));
    if (!fx_node) {
        trail_fx[12] = -1;
        trail_fx[7] = 1;
    } else
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 92) = OV_PTR_AT(BossDarkFalzVec3, trail_fx, 12);
}
