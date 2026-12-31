// FUN_overlay_29__02199bb8 - readable. matched: src/ov029/FUN_overlay_29__02199bb8.c
/* Return whether this Korse AI is acting as a follower of an active Akorse leader. */
#define OV_SELF_02199BB8
#include "psz_ov029.h"

int EnemyArca_KorseAiIsFollower(EnemyArcaKorseAi *ai)
{
    EnemyArcaKorseActor *actor = OV_PTR(EnemyArcaKorseActor *, ai->actor);
    if (actor->is_leader == 1)
        return 0;
    return ai->has_leader != 0;
}
