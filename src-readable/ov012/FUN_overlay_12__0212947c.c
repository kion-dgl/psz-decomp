// FUN_overlay_12__0212947c - readable. matched: src/ov012/FUN_overlay_12__0212947c.c
/* Return whether shared-trunk Meseta changes require a save write. */
#define OV_SELF_0212947C
#include "psz_ov012_b.h"

unsigned int CityFacB_StorageMesetaPanel_NeedsSave(unsigned int *self) {
    return self[2] == 0 ? self[6] : 0;
}
