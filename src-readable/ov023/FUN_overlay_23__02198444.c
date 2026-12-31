// FUN_overlay_23__02198444 - readable. matched: src/ov023/FUN_overlay_23__02198444.c
/* Assign a validated target handle and reset the Rappy retarget timer. */
#define OV_SELF_02198444
#include "psz_ov023.h"

void EnemyTower_RappyAiSetTarget(int *p,int id) {if(ItemSlot_IsValid(id)||FieldActorId_IsValid(id))p[13]=id;p[12]=g_EnemyTower_RappyRetargetTime;p[16]=0;PartyScore_Reset(p+8);}
