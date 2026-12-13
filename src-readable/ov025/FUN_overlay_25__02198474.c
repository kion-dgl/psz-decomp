// FUN_overlay_25__02198474 - readable. matched: src/ov025/FUN_overlay_25__02198474.c
/* Accelerate the Roc actor glide speed and clamp to the rare or normal species speed cap. */
#define OV_SELF_02198474
#define OV025_ROC_SPEED_VOLATILE_ARR
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_RocAccelerate(EnemyOzetteRocActor *actor)
{
    actor->move_speed += g_EnemyOzette_RocMinSpeed[4];
    if (**actor->species_info == ENEMY_OZETTE_ROC_RARE_SPECIES_ID) {
        int clamped = 0;
        if (g_EnemyOzette_RocMinSpeed[1] < actor->move_speed)
            clamped = 1;
        if (clamped)
            actor->move_speed = g_EnemyOzette_RocMinSpeed[1];
    } else {
        int clamped = 0;
        if (g_EnemyOzette_RocMinSpeed[2] < actor->move_speed)
            clamped = 1;
        if (clamped)
            actor->move_speed = g_EnemyOzette_RocMinSpeed[2];
    }
}

#ifdef __cplusplus
}
#endif
