// FUN_overlay_20__0219df74 - readable. matched: src/ov020/FUN_overlay_20__0219df74.c
/* Free Reyburn's meteor controller allocation if present. */
#define OV_SELF_0219DF74
#include "psz_ov020.h"

void BossReyburn_MeteorCtrlFree(char *p) { if(*OV_PTR(void **, (p+ 224))) { psz_delete(*OV_PTR(void **, (p+ 224))); *OV_PTR(void **, (p+ 224))=0; } }
