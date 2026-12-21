// FUN_overlay_23__02198e24 - readable. matched: src/ov023/FUN_overlay_23__02198e24.c
/* Allocate and construct the Booma AI state host. */
#define OV_SELF_02198E24
#include "psz_ov023.h"

void *EnemyTower_BoomaCreateAi(void) {
    void *ov_object=psz_new(0x54);
    if(ov_object) return EnemyTower_BoomaAiCtor(ov_object);
    return ov_object;
}
