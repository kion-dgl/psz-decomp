// FUN_overlay_28__0219a22c - readable. matched: src/ov028/FUN_overlay_28__0219a22c.c
/* Return whether Bolix is permitted to steer based on move flag bit 3 or armored mode. */
#define OV_SELF_0219A22C
#include "psz_ov028.h"

int EnemyParu_BolixCanSteer(EnemyParuBolixActor *actor)
{
    int steer_flag = OV028_BOOL_NEZ(actor->move_flags & 8);
    int is_armored = actor->armored_mode == 1;
    return steer_flag | is_armored;
}
