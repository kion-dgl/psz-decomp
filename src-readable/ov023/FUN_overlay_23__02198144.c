// FUN_overlay_23__02198144 - readable. matched: src/ov023/FUN_overlay_23__02198144.c
/* Forward a Rappy target-assignment packet to the AI controller. */
#define OV_SELF_02198144
#include "psz_ov023.h"

typedef void (*Call)(void *,int);

void EnemyTower_RappyHandleTargetPkt(void **self,int *packet) { ((Call)(OV_U32(g_EnemyTower_RappySetTargetThumb) + 0u))(self[4],packet[3]); }
