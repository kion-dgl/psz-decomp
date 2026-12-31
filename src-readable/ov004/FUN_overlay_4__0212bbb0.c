// FUN_overlay_4__0212bbb0 - readable. matched: src/ov004/FUN_overlay_4__0212bbb0.c
/* Map a touch shortcut selector ID to its small category code. */
#define OV_SELF_0212BBB0
#include "psz_ov004.h"

int FieldHud_TouchBarMapCategory(void *unused, unsigned int selector)
{
    switch (selector) {
    case 0:
        return 0;
    case 1:
        return 2;
    case 2:
        return 6;
    case 3:
        return 2;
    default:
        return 0;
    }
}
