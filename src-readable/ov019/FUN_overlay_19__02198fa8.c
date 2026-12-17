// FUN_overlay_19__02198fa8 - readable. matched: src/ov019/FUN_overlay_19__02198fa8.c
/* Spawn and position burst visual effect 8, marking the sub-object done once the effect expires. */
#define OV_SELF_02198FA8
#include "psz_ov019.h"

void BossDarkFalz_BurstFxUpdate(int *burst_fx, void *actor)
{
    int *fx_node;

    if (burst_fx[12] == -1)
        burst_fx[12] = FieldPropMgr_SpawnActor(actor, 8, 0, 0);
    fx_node = OV_PTR(int *, HandleTable_ResolveObject(actor, burst_fx[12]));
    if (fx_node) {
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 92) = OV_PTR_AT(BossDarkFalzVec3, burst_fx, 12);
        fx_node[57] |= 65536;
    } else
        burst_fx[7] = 1;
}
