// FUN_overlay_21__0219a798 - readable. matched: src/ov021/FUN_overlay_21__0219a798.c
/* Return whether every active party member has a nonzero readiness slot. */
#define OV_SELF_0219A798
#include "psz_ov021.h"

int BossOctoDiablo_AiAllPlayersReady(unsigned int *p) {int i;int ready=1;for(i=0;i<=3;i++)if(PartyMgr_GetSlotByPlayerId(i)&&!p[57+i])ready=0;return ready;}
