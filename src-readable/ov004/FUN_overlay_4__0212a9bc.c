// FUN_overlay_4__0212a9bc - readable. matched: src/ov004/FUN_overlay_4__0212a9bc.c
/* Reset minimap marker groups selectively by retained mode plus the portal marker. */
#define OV_SELF_0212A9BC
#include "psz_ov004.h"

void FieldHud_MinimapResetGroups(char *p, int mode)
{
    int i;
    if (mode!=1&&mode!=2) {
        for (i=0; i<4; i++) {
            G10_IconApplyDefaults(p+24+i*20);
            OV_S32_AT(p+40, i*20)=0;
            p[792+i]=0;
        }
    }
    if (mode&&mode!=2) {
        for (i=0; i<8; i++) {
            G10_IconApplyDefaults(p+104+i*20);
            OV_S32_AT(p+120, i*20)=0;
        }
    }
    if (mode&&mode!=1) {
        for (i=0; i<25; i++) {
            G10_IconApplyDefaults(p+264+i*20);
            OV_S32_AT(p+280, i*20)=0;
        }
    }
    G10_IconApplyDefaults(p+764);
    OV_S32_AT(p, 780)=0;
}
