// FUN_overlay_21__0219d3e0 - readable. matched: src/ov021/FUN_overlay_21__0219d3e0.c
/* Disable tentacle hitboxes and play the flinch recoil animation track. */
#define OV_SELF_0219D3E0
#include "psz_ov021.h"

void BossOctoDiablo_TentState10FlinchEnter(int *p) {int *parent=OV_PTR(int *, p[2]),*child=OV_PTR(int *, p[1]);p[3]=parent[10];p[4]=parent[11];p[5]=parent[12];G9EnemyPart_SetHitFlag(child,p[4],0);G9EnemyPart_SetHitFlag(child,p[5],0);if(parent[4]==0)StageEvent_StartTrack(child,p[3],24,4096,0);else if(parent[4]==1)StageEvent_StartTrack(child,p[3],46,4096,0);}
