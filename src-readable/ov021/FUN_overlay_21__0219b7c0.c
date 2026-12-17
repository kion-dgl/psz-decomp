// FUN_overlay_21__0219b7c0 - readable. matched: src/ov021/FUN_overlay_21__0219b7c0.c
/* Wait for the tentacle emerge animation track to finish before marking ready. */
#define OV_SELF_0219B7C0
#include "psz_ov021.h"

void BossOctoDiablo_TentState01EmergeUpdate(void **p) { unsigned int *child=p[2]; if(StageEvent_IsTrackEmpty(p[1],child[10]))child[6]=2; }
