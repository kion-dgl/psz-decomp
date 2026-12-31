// FUN_overlay_12__0212cc94 - readable. matched: src/ov012/FUN_overlay_12__0212cc94.c
/* Scan all 100 titles and unlock the first newly-satisfied title. */
#define OV_SELF_0212CC94
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacB_Title_UnlockNextEligible(void) {
    unsigned char *save = PlayRecord_GetActive();
    if (OV012B_BOOL_Z(OV_S8(save[6]) >= 100)) {
        unsigned char *conditions = g_CityFacB_TitleCondTable;
        unsigned int i;
        for (i = 0; i < 100; ++i) {
            if (!TitleFlag_IsSet(i, save + 10) && CityFacB_TitleCond_Evaluate(conditions + 28 * i)) {
                if (CityFacB_TitleFlags_TrySetBit(i, save + 10))
                    save[6] = OV_S8(save[6]) + 1;
                return i;
            }
        }
    }
    return -1;
}

#ifdef __cplusplus
}
#endif
