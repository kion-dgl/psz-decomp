// FUN_overlay_23__02199dec - readable. matched: src/ov023/FUN_overlay_23__02199dec.c
/* Forward a Mother target/stance packet to the AI controller. */
#define OV_SELF_02199DEC
#include "psz_ov023.h"

typedef void (*Call)(void *,int,int);

void EnemyTower_MotherHandleSyncPkt(void **self,char *packet) { ((Call)(OV_U32(g_EnemyTower_MotherSetTargetThumb) + 0u))(self[4],OV_S32_AT(packet, 12),OV_S8_AT(packet, 16)); }
