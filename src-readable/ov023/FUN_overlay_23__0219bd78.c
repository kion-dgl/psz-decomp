// FUN_overlay_23__0219bd78 - readable. matched: src/ov023/FUN_overlay_23__0219bd78.c
/* Check whether the local console is host for Mother AI decisions. */
#define OV_SELF_0219BD78
#include "psz_ov023.h"

typedef int (*Call)(void *);

int EnemyTower_MotherIsLocalHost(void *unused_receiver) { return ((Call)(OV_U32(g_EnemyTower_IsLocalHostThumb) + 0u))((void *)(OV_U32(g_EnemyTower_GameConfig) + 0u)); }
