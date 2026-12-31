// FUN_overlay_23__021980ac - readable. matched: src/ov023/FUN_overlay_23__021980ac.c
/* Apply a received Rappy sync snapshot and register alert state. */
#define OV_SELF_021980AC
#include "psz_ov023.h"

void EnemyTower_RappyApplySync(unsigned int *p,int *d) {void *actor_ref=OV_VPTR(p[4]);if(d[1])FieldCache_InsertOrUpdate(g_EnemyTower_EnemyPoolMgr+116,p[3],3,0,0,0);EnemyTower_RappyAiSetTarget(actor_ref,d[0]);}
