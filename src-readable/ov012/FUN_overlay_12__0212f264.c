// FUN_overlay_12__0212f264 - readable. matched: src/ov012/FUN_overlay_12__0212f264.c
/* Check whether an enemy ID is in the Collector manager's newly-unlocked list. */
#define OV_SELF_0212F264
#include "psz_ov012_b.h"

int CityFacB_Bestiary_IsNewlyUnlocked(void *unused, int value) {
    unsigned char *ptr = CityFacB_CatalogMgr_GetProgress();
    if (ptr) {
        int count_cur = *OV_S32PTR((ptr + 184)), i;
        for (i = 0; i < count_cur; i++)
            if (OV_U8(value) == ptr[i]) return 1;
    }
    return 0;
}
