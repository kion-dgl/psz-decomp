// FUN_overlay_20__0219df1c - readable. matched: src/ov020/FUN_overlay_20__0219df1c.c
/* Allocate and reset Reyburn's ground meteor/flame-wave controller. */
#define OV_SELF_0219DF1C
#include "psz_ov020.h"

void BossReyburn_MeteorCtrlAlloc(char *p) { *OV_PTR(void **, (p+ 224))=psz_new(52); BossReyburn_MeteorCtrlReset(*OV_PTR(void **, (p+ 224))); }
