// FUN_overlay_29__02199b4c - readable. matched: src/ov029/FUN_overlay_29__02199b4c.c
/* Increment Korse consecutive strafe counter and report whether more strafes remain. */
#define OV_SELF_02199B4C
#include "psz_ov029.h"

int EnemyArca_KorseAiAdvanceStrafeCount(EnemyArcaKorseAi *ai)
{
    unsigned int next_count = ai->strafe_repeat_count + 1;
    ai->strafe_repeat_count = next_count;
    return OV_U32(ai->strafe_repeat_limit) >= next_count;
}
