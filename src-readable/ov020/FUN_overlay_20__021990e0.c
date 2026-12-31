// FUN_overlay_20__021990e0 - readable. matched: src/ov020/FUN_overlay_20__021990e0.c
/* Zero a 48-byte AI action command structure and reset its target and action IDs. */
#define OV_SELF_021990E0
#include "psz_ov020.h"

int BossReyburn_CommandClear(char *p) { Mem_FillZeroBytes(p,0,48); *OV_PTR(unsigned int *, (p+4))=~0U; p[1]=-1; return -1; }
