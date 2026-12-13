// FUN_overlay_28__0219a250 - readable. matched: src/ov028/FUN_overlay_28__0219a250.c
/* Return whether Bolix is permitted to advance based on move flags bits 1/2 or armored mode. */
#define OV_SELF_0219A250
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyParu_BolixCanAdvance(EnemyParuBolixActor *actor)
{
    unsigned int flags_val = actor->move_flags;
    int bit1_on = OV_BOOL_TEST(flags_val & 2);
    int bit2_on = OV_BOOL_TEST(flags_val & 4);
    int is_armored = OV_BOOL_TEST(actor->armored_mode == 1);
    return bit1_on | bit2_on | is_armored;
}

#ifdef __cplusplus
}
#endif
