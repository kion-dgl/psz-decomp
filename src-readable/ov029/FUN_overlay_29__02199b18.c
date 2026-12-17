// FUN_overlay_29__02199b18 - readable. matched: src/ov029/FUN_overlay_29__02199b18.c
/* Check whether Korse can enter aim state based on target range and cooldown toggle. */
#define OV_SELF_02199B18
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyArca_KorseAiCheckAimWindow(EnemyArcaKorseAi *ai, const int *dist_sq)
{
    if (ai->aim_cooldown_flag == 1) {
        ai->aim_cooldown_flag = 0;
        return 0;
    }
    if (OV029_CPP_BOOL_NZ(*dist_sq > g_EnemyArca_KorseSquadState[0]))
        return 0;
    ai->aim_cooldown_flag = 1;
    return 1;
}

#ifdef __cplusplus
}
#endif
