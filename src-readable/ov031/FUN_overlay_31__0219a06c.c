// FUN_overlay_31__0219a06c - readable. matched: src/ov031/FUN_overlay_31__0219a06c.c
/* Spawn a burst particle effect at the Blade's current world position. */
#define OV_SELF_0219A06C
#include "psz_ov031.h"

void BossMother_BladeSpawnBurstFx(BossMotherBladeActor *blade)
{
    BossMotherBurstReq req;

    G10_ProjDescInit(&req);
    req.kind = 40;
    req.owner_id = blade->actor_id;
    req.pos = blade->pos;
    req.scale = g_BossMother_BurstScale;
    G10_ProjSpawnObject(&req, 0, 0);
}
