// FUN_overlay_23__02199a18 - readable. matched: src/ov023/FUN_overlay_23__02199a18.c
/* Allocate and construct the Mother AI state host. */
#define OV_SELF_02199A18
#include "psz_ov023.h"

void *EnemyTower_MotherCreateAi(void) {
    void *ov_object=psz_new(0xfc);
    if(ov_object) return EnemyTower_MotherAiCtor(ov_object);
    return ov_object;
}
