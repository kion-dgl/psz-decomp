// FUN_overlay_19__02198920 - readable. matched: src/ov019/FUN_overlay_19__02198920.c
/* Compute the world-space position one unit forward from Dark Falz's current position. */
#define OV_SELF_02198920
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
struct BossDarkFalzPosView {
    int pad[14];
    BossDarkFalzVec3 pos;
    const BossDarkFalzVec3 &getPos() const { return pos; }
};

void BossDarkFalz_GetForwardOffsetPos(BossDarkFalzVec3 *out_pos, BossDarkFalzPosView *actor)
{
    out_pos->x = 0;
    out_pos->y = 0;
    out_pos->z = 0;
    G8EnemyActor_GetForward(actor, out_pos);
    const BossDarkFalzVec3 &origin = actor->getPos();
    out_pos->x += origin.x;
    out_pos->y += origin.y;
    out_pos->z += origin.z;
}
}
#endif
