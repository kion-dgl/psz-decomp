// FUN_overlay_12__0212d938 - readable. matched: src/ov012/FUN_overlay_12__0212d938.c
/* Copy the newly-unlocked enemy, quest, and title lists into the popup. */
#define OV_SELF_0212D938
#include "psz_ov012_b.h"

void *CityFacB_UnlockPopup_CopyProgress(unsigned char *ctx, const unsigned char *in) {
    int i;
    *OV_PTR(Copy_overlay_12__0212d938_1_69 *, (ctx))=*OV_PTR(const Copy_overlay_12__0212d938_1_69 *, (in));
    *OV_PTR(Copy_overlay_12__0212d938_1_12 *, (ctx+69))=*OV_PTR(const Copy_overlay_12__0212d938_1_12 *, (in+69));
    *OV_PTR(Copy_overlay_12__0212d938_1_100 *, (ctx+81))=*OV_PTR(const Copy_overlay_12__0212d938_1_100 *, (in+81));
    *OV_PTR(Vec *, (ctx+184))=*OV_PTR(const Vec *, (in+184));
    return ctx;
}
