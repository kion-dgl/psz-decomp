// FUN_overlay_12__0212c24c - readable. matched: src/ov012/FUN_overlay_12__0212c24c.c
/* Copy up to 256 bytes of a NUL-terminated string into a dialog buffer. */
#define OV_SELF_0212C24C
#include "psz_ov012_b.h"

void CityFacB_ConfirmDlg_CopyString(char *desc, const signed char *obj) {
    const signed char *orig;
    int i;
    *desc = 0;
    if (obj) {
        orig = obj;
        for (i = 0; i < 256; i++, obj++) {
            if (*obj == 0) {
                crt_memcpy(desc, orig, i + 1);
                return;
            }
        }
    }
}
