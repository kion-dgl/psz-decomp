// FUN_overlay_4__02126504 - readable. matched: src/ov004/FUN_overlay_4__02126504.c
/* Draw the active inventory group tab marker unless in direct-list state 10. */
#define OV_SELF_02126504
#include "psz_ov004.h"

typedef struct
{
    int v[4];
}
FieldHud_ItemMenuDrawGroupTab_T;
void FieldHud_ItemMenuDrawGroupTab(int *p)
{
    FieldHud_ItemMenuDrawGroupTab_T positions;
    int t[4];
    if (p[0]!=10) {
        positions=*(FieldHud_ItemMenuDrawGroupTab_T *)((unsigned int)g_FieldHud_ItemGroupTabPosX);
        vec16_zero(t);
        OV_S16_AT(t, 0)=p[0]==3?2:3;
        t[2]=positions.v[p[25]];
        t[3]=0xeb000;
        SubHudSprite_Submit(t, p[37]);
    }
}
