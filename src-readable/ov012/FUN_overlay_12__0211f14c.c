// FUN_overlay_12__0211f14c - readable. matched: src/ov012/FUN_overlay_12__0211f14c.c
/* Initialize a quest list row sprite descriptor and zero its 256-byte text buffer. */
#define OV_SELF_0211F14C
#define OV012A_V_AT1_MI_CPUFILLFAST_1
#include "psz_ov012_a.h"

unsigned int *CityFacA_QuestRowItemCtor(unsigned int *p) {vec16_zero(p);p[68]=0;p[69]=0;p[70]=0;p[71]=0;AT1_MI_CpuFillFast(0,p+4,256);return p;}
