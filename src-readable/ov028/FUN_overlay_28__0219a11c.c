// FUN_overlay_28__0219a11c - readable. matched: src/ov028/FUN_overlay_28__0219a11c.c
/* Allocate and construct a Bolix enemy actor. */
#define OV_SELF_0219A11C
#include "psz_ov028.h"

void *EnemyParu_BolixCreate(unsigned int actor_id, unsigned int res_id)
{
    void *actor_mem = psz_new(ENEMY_PARU_BOLIX_ACTOR_SIZE);
    if (actor_mem)
        return EnemyParu_BolixCtor(actor_mem, actor_id, res_id);
    return actor_mem;
}
