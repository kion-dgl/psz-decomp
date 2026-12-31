// FUN_overlay_23__02197f9c - readable. matched: src/ov023/FUN_overlay_23__02197f9c.c
/* Allocate and construct the Rappy AI state host. */
#define OV_SELF_02197F9C
#include "psz_ov023.h"

void *EnemyTower_RappyCreateAi(void) {
    void *ov_object=psz_new(0x54);
    if(ov_object) return EnemyTower_RappyAiCtor(ov_object);
    return ov_object;
}
