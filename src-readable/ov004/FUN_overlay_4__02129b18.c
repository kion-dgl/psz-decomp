// FUN_overlay_4__02129b18 - readable. matched: src/ov004/FUN_overlay_4__02129b18.c
/* Classify a stat modifier as debuff (1), buff (0), or neutral (-1). */
#define OV_SELF_02129B18
#include "psz_ov004.h"

unsigned int FieldHud_BadgeGetStatSign(void *p, int value) { if (value < 0) return 1; if (value > 0) return 0; return 0xffffffffu; }
