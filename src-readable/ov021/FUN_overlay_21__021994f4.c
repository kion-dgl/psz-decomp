// FUN_overlay_21__021994f4 - readable. matched: src/ov021/FUN_overlay_21__021994f4.c
/* Flag an incoming stage record when Phase 2 is active or event ID 13 is received. */
#define OV_SELF_021994F4
#include "psz_ov021.h"

void BossOctoDiablo_OnStageEvent(char *p,unsigned int *record,unsigned int event) { if(OV_U32_AT(p, 0x110)||event==13) record[8]=1; }
