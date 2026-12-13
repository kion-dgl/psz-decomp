// FUN_overlay_4__0212a980 - readable. matched: src/ov004/FUN_overlay_4__0212a980.c
/* Reset one minimap marker slot in primary marker group A. */
#define OV_SELF_0212A980
#include "psz_ov004.h"

void FieldHud_MinimapClearGroupASlot(char *p, int index)
{
    int offset=index*20;
    G10_IconApplyDefaults(p+264+offset);
    OV_U32_AT(p+280, offset)=0;
}
