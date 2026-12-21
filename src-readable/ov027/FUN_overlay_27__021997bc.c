// FUN_overlay_27__021997bc - readable. matched: src/ov027/FUN_overlay_27__021997bc.c
/* Toggle Armadillo body vs shell hit parts based on whether it is rolling. */
#define OV_SELF_021997BC
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_ArmadilloSyncHitParts(EnemyMakaraArmadilloActor *actor)
{
    if (!Actor_IsInactive(actor)) {
        int body_hit = 1;
        int shell_hit = 0;
        int is_rolling = OV_BOOL_TEST(actor->roll_state != ENEMY_MAKARA_HANDLE_NONE);
        if (is_rolling) {
            body_hit = 0;
            shell_hit = 1;
        }
        G9EnemyPart_SetHitFlag(actor, 0, body_hit);
        G9EnemyPart_SetHitFlag(actor, 1, shell_hit);
    }
}

#ifdef __cplusplus
}
#endif
