// FUN_overlay_24__02198dbc - readable. matched: src/ov024/FUN_overlay_24__02198dbc.c
/* Allocate and construct a Snake (Garapython/Garahadan) enemy actor. */
#define OV_SELF_02198DBC
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeActor_Create(unsigned int mgr_id, unsigned int enemy_kind)
{
    void *actor = psz_new(ENEMY_GURHACIA_SNAKE_ACTOR_SIZE);
    if (actor)
        return EnemyGurhacia_SnakeActor_Ctor(actor, mgr_id, enemy_kind);
    return actor;
}
