// FUN_overlay_23__02199380 - readable. matched: src/ov023/FUN_overlay_23__02199380.c
/* Start the Booma spawn track and disable its active collision slot. */
#define OV_SELF_02199380
#include "psz_ov023.h"

void EnemyTower_BoomaSpawnEnter(void **p) {void *actor_ref=p[1];StageEvent_StartTrack(actor_ref,0,0,4096,0);ColliderList_SetSlotActive(actor_ref,0,0);}
