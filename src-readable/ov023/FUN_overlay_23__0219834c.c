// FUN_overlay_23__0219834c - readable. matched: src/ov023/FUN_overlay_23__0219834c.c
/* Register Rappy aggro in the alert pool and queue the flinch state. */
#define OV_SELF_0219834C
#include "psz_ov023.h"

void EnemyTower_RappyAiOnHit(unsigned int *p) {FieldCache_InsertOrUpdate(OV_PTR(char *, g_EnemyTower_EnemyPoolMgr)+116,(OV_PTR(int *, p[1]))[3],3,0,0,0);StageStateMachine_QueueNext(p,p[19]);}
