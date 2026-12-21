// FUN_overlay_12__0212767c - readable. matched: src/ov012/FUN_overlay_12__0212767c.c
/* Format the weapon name, target attribute, and fee into the confirm prompt. */
#define OV_SELF_0212767C
#define OV012A_V_CITYFACA_FORTIFYGETATTRLABEL_1
#include "psz_ov012_a.h"

char *CityFacA_FortifyFormatConfirm(char *self) {
    void *first = CityFacA_FortifyFormatWeaponName(self);
    void *second = CityFacA_FortifyGetAttrLabel(self);
    if (first && second) {
        CityFacA_Resource_0212767C *r = *(CityFacA_Resource_0212767C **)(self + 12);
        char *format = r->table->text(r, 17);
        char *third = CityFacA_FortifyFormatCost(self);
        TextFmt_Printf(g_CityFacA_FortifyConfirmBuf, 256, format, first, second, third);
        return g_CityFacA_FortifyConfirmBuf;
    }
    return 0;
}
