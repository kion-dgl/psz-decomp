// FUN_overlay_12__02126ad0 - readable. matched: src/ov012/FUN_overlay_12__02126ad0.c
/* Format the weapon name, element name, and fee into the synthesis confirm prompt. */
#define OV_SELF_02126AD0
#include "psz_ov012_a.h"

char *CityFacA_ElemSynthFormatConfirm(char *self) {
    void *first = CityFacA_ElemSynthFormatWeaponName(self);
    void *second = CityFacA_ElemSynthFormatElemName(self);
    if (first && second) {
        CityFacA_Resource_02126AD0 *r = *(CityFacA_Resource_02126AD0 **)(self + 12);
        char *format = r->table->text(r, 6);
        char *third = CityFacA_ElemSynthFormatCost(self);
        TextFmt_Printf(g_CityFacA_ElemSynthConfirmBuf, 256, format, first, second, third);
        return g_CityFacA_ElemSynthConfirmBuf;
    }
    return 0;
}
