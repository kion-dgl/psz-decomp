// FUN_overlay_15__0212d964 - readable. matched: src/ov015/FUN_overlay_15__0212d964.c
/* Return whether a manual settings row is currently editable. */
#define OV_SELF_0212D964
#include "psz_ov015_a.h"

int WifiPlayA_ManualSettingsIsItemEnabled(unsigned action) {
    unsigned char *s = WifiPlayB_ConfigGetActiveSlot();
    int allowed = 1;
    switch (action) {
    case 7: if (!s[245]) allowed = 0; break;
    case 0: case 1: if ((unsigned char)(s[231] + 255) <= 1) allowed = 0; break;
    case 4: case 5: case 6: if (s[245]) allowed = 0; break;
    case 9: case 10: if (s[246]) allowed = 0; break;
    }
    return allowed;
}
