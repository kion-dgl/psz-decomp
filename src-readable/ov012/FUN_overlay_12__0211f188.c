// FUN_overlay_12__0211f188 - readable. matched: src/ov012/FUN_overlay_12__0211f188.c
/* Reset a quest list row sprite to default attributes and clear its text buffer. */
#define OV_SELF_0211F188
#include "psz_ov012_a.h"

void CityFacA_QuestRowItemClear(unsigned int *p) {G10_IconApplyDefaults(p);p[68]=0;p[69]=0;AT1_MI_CpuFillFast(0,p+4,256);p[70]=0;p[71]=0;}
