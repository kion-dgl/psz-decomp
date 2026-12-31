// FUN_overlay_12__02126b20 - readable. matched: src/ov012/FUN_overlay_12__02126b20.c
/* Format the synthesized weapon name and resulting element level message. */
#define OV_SELF_02126B20
#include "psz_ov012_a.h"

char *CityFacA_ElemSynthFormatResult(char *self) {
    void *first = CityFacA_ElemSynthFormatWeaponName(self);
    char *player = EquipBag_GetInstance();
    int *item = G8ActionMgr_LookupEntry(player + 16, OV012A_DEREF_S32(self + 16));
    char value[3], *format;
    CityFacA_Resource_02126B20 *r;
    if (first && !EquipItem_IsEmpty(item)) {
        TextFmt_Printf(value, 3, g_CityFacA_ElemSynthFmtStr, (item[2] & 0xe00) >> 9);
        r = *(CityFacA_Resource_02126B20 **)(self + 12);
        format = r->table->text(r, 5);
        TextFmt_Printf(g_CityFacA_ElemSynthResultBuf, 256, format, first, value);
        return g_CityFacA_ElemSynthResultBuf;
    }
    return 0;
}
