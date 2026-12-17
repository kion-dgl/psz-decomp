// FUN_overlay_23__0219a318 - readable. matched: src/ov023/FUN_overlay_23__0219a318.c
/* Tick the Mother pattern controller and queued state dispatcher. */
#define OV_SELF_0219A318
#include "psz_ov023.h"

void EnemyTower_MotherAiUpdate(void *self) { EnemyTower_MotherPatCtrlUpdate(self); EnemyTower_MotherQueueDispatch(self); }
