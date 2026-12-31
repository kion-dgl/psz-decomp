// FUN_overlay_27__0219ba8c - readable. matched: src/ov027/FUN_overlay_27__0219ba8c.c
/* Return 1 if the Tiger AI controller is executing a non-default state. */
#define OV_SELF_0219BA8C
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyMakara_TigerAiIsBusy(EnemyMakaraTigerAi *ai)
{
    if (OV_BOOL_TEST(ai->current_state == ai->default_state) != 1)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
