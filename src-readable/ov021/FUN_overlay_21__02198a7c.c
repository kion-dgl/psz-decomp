// FUN_overlay_21__02198a7c - readable. matched: src/ov021/FUN_overlay_21__02198a7c.c
/* Tick all four Octo Diablo tentacle sub-controllers. */
#define OV_SELF_02198A7C
#include "psz_ov021.h"

void BossOctoDiablo_UpdateAllTentacles(char *p) { int i; for(i=0;i<4;i++)BossOctoDiablo_TentacleUpdate(OV_PTR_AT(char *, p, 0xec)+i*0xbc); }
