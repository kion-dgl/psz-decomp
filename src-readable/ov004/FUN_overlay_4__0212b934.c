// FUN_overlay_4__0212b934 - readable. matched: src/ov004/FUN_overlay_4__0212b934.c
/* Reset and free the touch shortcut bar singleton and clear its global pointer. */
#define OV_SELF_0212B934
#include "psz_ov004.h"

void FieldHud_TouchBarDestroy(void) {
    int *p = g_FieldHud_TouchBarInst;
    if (p) {
        if (p) {
            *p = -1;
            psz_delete(p);
        }
        g_FieldHud_TouchBarInst = 0;
    }
}
