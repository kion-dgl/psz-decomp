// FUN_overlay_12__0211f17c - readable. matched: src/ov012/FUN_overlay_12__0211f17c.c
/* Zero the four scroll-viewport tracking words of a quest list. */
#define OV_SELF_0211F17C
#include "psz_ov012_a.h"

void CityFacA_QuestScrollViewReset(char *p)
{
    OV012A_DEREF_S32(p + 0) = 0;
    OV012A_DEREF_S32(p + 4) = 0;
    OV012A_DEREF_S32(p + 8) = 0;
    OV012A_DEREF_S32(p + 12) = 0;
}
