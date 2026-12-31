// FUN_overlay_21__0219da44 - readable. matched: src/ov021/FUN_overlay_21__0219da44.c
/* Count down idle frames before queueing the default AI state. */
#define OV_SELF_0219DA44
#include "psz_ov021.h"

void BossOctoDiablo_State02IdleUpdate(unsigned int *p) {unsigned int *parent=OV_PTR(unsigned int *, p[2]);if(parent[47]){parent[32]=16;StageStateMachine_QueueDefault(parent);}else if(p[3]>60){parent[32]=0;StageStateMachine_QueueDefault(parent);}p[3]++;}
