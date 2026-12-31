// FUN_overlay_28__0219aab0 - readable. matched: src/ov028/FUN_overlay_28__0219aab0.c
/* Allocate and construct an Izmaela enemy actor. */
#define OV_SELF_0219AAB0
#include "psz_ov028.h"

void *EnemyParu_IzmaelaCreate(unsigned int actor_id, unsigned int res_id)
{
    void *actor_mem = psz_new(ENEMY_PARU_IZMAELA_ACTOR_SIZE);
    if (actor_mem)
        return EnemyParu_IzmaelaCtor(actor_mem, actor_id, res_id);
    return actor_mem;
}
