// FUN_overlay_23__02199d30 - readable. matched: src/ov023/FUN_overlay_23__02199d30.c
/* Copy the active party target world position into Mother aim state. */
#define OV_SELF_02199D30
#include "psz_ov023.h"

void EnemyTower_MotherAimTargetPos(EnemyTowerAimActor *actor_obj)
{
    EnemyTowerAimSub *aim_sub = &actor_obj->sub;

    if (aim_sub->effect) {
        unsigned char *member_actor = OV_PTR(unsigned char *, PartyMgr_GetMemberActor(aim_sub->idx));
        if (member_actor) {
            EnemyTowerVec3 aim_pos;
            vec3_copy(&aim_pos, member_actor + 156);
            aim_pos.y = ENEMY_TOWER_FX_ONE;
            OV023_VEC3_AT(aim_sub->effect, 92) = aim_pos;
        }
    }
}
