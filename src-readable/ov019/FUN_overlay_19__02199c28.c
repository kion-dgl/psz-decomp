// FUN_overlay_19__02199c28 - readable. matched: src/ov019/FUN_overlay_19__02199c28.c
/* Ensure an orbiting orb's visual effects exist, then step its motion, state machine, and hitbox/minimap sync. */
#define OV_SELF_02199C28
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
void BossDarkFalz_OrbitOrbUpdate(BossDarkFalzOrbUpdateIf *orb_if, void *actor)
{
    int *orb = OV_PTR(int *, orb_if);

    if (orb[12] == -1)
        orb[12] = FieldPropMgr_SpawnActor(actor, 11, 1, 0);
    if (orb[13] == -1)
        orb[13] = FieldPropMgr_SpawnActor(actor, orb[10] + 12, 1, 0);
    BossDarkFalz_OrbitOrbStepMotion(orb, actor);
    orb_if->updateState(actor);
    BossDarkFalz_OrbitOrbUpdateHitAndMap(orb, actor);
}
}
#endif
