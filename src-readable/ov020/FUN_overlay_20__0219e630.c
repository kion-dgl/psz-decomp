// FUN_overlay_20__0219e630 - readable. matched: src/ov020/FUN_overlay_20__0219e630.c
/* Allocate and reset Reyburn's ground shockwave ring controller. */
#define OV_SELF_0219E630
#include "psz_ov020.h"

void BossReyburn_ShockwaveCtrlAlloc(char *p) { *OV_PTR(void **, (p+ 228))=psz_new(32); BossReyburn_ShockwaveCtrlReset(*OV_PTR(void **, (p+ 228))); }
