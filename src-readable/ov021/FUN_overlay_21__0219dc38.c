// FUN_overlay_21__0219dc38 - readable. matched: src/ov021/FUN_overlay_21__0219dc38.c
/* Clear active slam flags on the boss actor and AI host when exiting slam. */
#define OV_SELF_0219DC38
#include "psz_ov021.h"

void BossOctoDiablo_State05SlamExit(void **p) { char *a=p[1],*b=p[2]; OV_U32_AT(b, 0x80)=1; OV_U32_AT(a, 0x114)=0; }
