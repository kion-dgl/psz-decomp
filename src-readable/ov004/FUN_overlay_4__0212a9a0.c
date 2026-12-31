// FUN_overlay_4__0212a9a0 - readable. matched: src/ov004/FUN_overlay_4__0212a9a0.c
/* Reset one minimap marker slot in secondary marker group B. */
#define OV_SELF_0212A9A0
#include "psz_ov004.h"

void FieldHud_MinimapClearGroupBSlot(char *p, unsigned int index)
{
    unsigned int offset=index*20;
    G10_IconApplyDefaults(p+104+offset);
    OV_U32_AT(p+120, offset)=0;
}
