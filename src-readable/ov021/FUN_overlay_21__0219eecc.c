// FUN_overlay_21__0219eecc - readable. matched: src/ov021/FUN_overlay_21__0219eecc.c
/* Broadcast the wait/retract command to all four tentacles. */
#define OV_SELF_0219EECC
#include "psz_ov021.h"

void BossOctoDiablo_State03WaitEnter(unsigned int *p) { BossOctoDiablo_BroadcastTentacleCmd(OV_VPTR(p[1]),1); p[4]=0; p[3]=0; }
