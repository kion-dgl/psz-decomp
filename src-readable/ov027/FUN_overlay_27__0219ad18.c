// FUN_overlay_27__0219ad18 - readable. matched: src/ov027/FUN_overlay_27__0219ad18.c
/* Handle Bat hit callback by queueing the flinch state via Thumb trampoline. */
#define OV_SELF_0219AD18
#include "psz_ov027.h"

void EnemyMakara_BatAiOnHit(EnemyMakaraBatAi *ai)
{
    OV027_CALL_QUEUE_NEXT(ai, ai->state_flinch);
}
