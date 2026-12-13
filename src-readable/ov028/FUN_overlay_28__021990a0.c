// FUN_overlay_28__021990a0 - readable. matched: src/ov028/FUN_overlay_28__021990a0.c
/* Allocate and construct a Frunaked enemy actor. */
#define OV_SELF_021990A0
#include "psz_ov028.h"

void *EnemyParu_FrunakedCreate(unsigned int actor_id, unsigned int res_id)
{
    void *actor_mem = psz_new(ENEMY_PARU_FRUNAKED_ACTOR_SIZE);
    if (actor_mem)
        return EnemyParu_FrunakedCtor(actor_mem, actor_id, res_id);
    return actor_mem;
}
