// FUN_overlay_12__0212daf8 - readable. matched: src/ov012/FUN_overlay_12__0212daf8.c
/* Format one newly-unlocked enemy, quest, or title line into an output buffer. */
#define OV_SELF_0212DAF8
#include "psz_ov012_b.h"

int CityFacB_UnlockPopup_FormatEntry(Obj_12_daf8 *self, char *output, int index) {
    const char *value, *format;
    int category = self->category;
    if (category <= -1 || category >= 3) return 0;
    if (index < 0 || self->counts[category] <= index) return 0;
    value = 0;
    format = 0;
    switch (category) {
    case 0:
        format = CityFacB_CatalogMgr_LookupMsg(0, 0);
        value = CityFacB_CatalogMgr_LookupGlobalOrLocal(self->arr0[index]);
        break;
    case 1:
        format = CityFacB_CatalogMgr_LookupMsg(0, 1);
        value = CityFacB_CatalogMgr_LookupMsg(7, self->arr1[index]);
        break;
    case 2:
        format = CityFacB_CatalogMgr_LookupMsg(0, 2);
        value = CityFacB_CatalogMgr_LookupMsg(5, self->arr2[index]);
        break;
    }
    if (!format || !value) return 0;
    return TextFmt_Printf(output, 33, format, value);
}
