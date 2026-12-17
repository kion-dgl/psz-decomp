// FUN_overlay_21__0219e3fc - readable. matched: src/ov021/FUN_overlay_21__0219e3fc.c
/* Wait for tentacles to become ready under current difficulty before returning to idle. */
#define OV_SELF_0219E3FC
#include "psz_ov021.h"

void BossOctoDiablo_State13TentacleCmdUpdate(int *p) {int *child=OV_PTR(int *, p[1]);if(BossOctoDiablo_AreTentaclesReadyExcept(child,4)){int *parent=OV_PTR(int *, p[2]);if(StageQuest_GetDifficulty(child)==2)child[69]=1;parent[32]=4;StageStateMachine_QueueDefault(parent);}}
