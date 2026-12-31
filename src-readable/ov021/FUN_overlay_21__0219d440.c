// FUN_overlay_21__0219d440 - readable. matched: src/ov021/FUN_overlay_21__0219d440.c
/* Wait for the tentacle flinch animation track to complete. */
#define OV_SELF_0219D440
#include "psz_ov021.h"

void BossOctoDiablo_TentState10FlinchUpdate(unsigned int *p) { unsigned int *child=OV_PTR(unsigned int *, p[2]); if(StageEvent_IsTrackEmpty(OV_VPTR(p[1]),p[3]))child[6]=~0U; }
