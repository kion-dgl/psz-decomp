// FUN_overlay_23__0219c6b4 - readable. matched: src/ov023/FUN_overlay_23__0219c6b4.c
/* Run Mother glide-combo sub-updates for timer, move, aim, and combo. */
#define OV_SELF_0219C6B4
#include "psz_ov023.h"

void EnemyTower_MotherGlideUpdate(void *p) { EnemyTower_MotherGlideTickTimer(p); EnemyTower_MotherGlideStepMove(p); EnemyTower_MotherGlideSteerYaw(p); EnemyTower_MotherGlideTickSwing(p); }
