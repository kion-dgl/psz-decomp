// FUN_overlay_21__0219d554 - readable. matched: src/ov021/FUN_overlay_21__0219d554.c
/* Hide the tentacle model part upon exiting Tentacle State 11 (Defeat). */
#define OV_SELF_0219D554
#include "psz_ov021.h"

void BossOctoDiablo_TentState11DefeatExit(unsigned int *p) {unsigned int *child=OV_PTR(unsigned int *, p[1]);ModelPartList_SetPartVisible(child,p[3],0);child[160]++;(OV_PTR(unsigned int *, p[2]))[32]=1;}
