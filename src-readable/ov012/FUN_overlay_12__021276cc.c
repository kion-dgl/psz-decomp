// FUN_overlay_12__021276cc - readable. matched: src/ov012/FUN_overlay_12__021276cc.c
/* Format the fortified attribute name and percentage change result string. */
#define OV_SELF_021276CC
#define OV012A_ARM_MEM_FILLZEROBYTES
#include "psz_ov012_a.h"

char *CityFacA_FortifyFormatResult(char *self)
{
    char *name = CityFacA_FortifyGetAttrLabel(self);
    char first[10], second[10], *format;
    int a, b;
    CityFacA_Resource_021276CC *r;

    if (name) {
        a = OV012A_DEREF_S32(self + 28);
        b = OV012A_DEREF_S32(self + 32);
        Mem_FillZeroBytes(first, 0, 10);
        Mem_FillZeroBytes(second, 0, 10);
        TextFmt_Printf(first, 10, g_CityFacA_FortifyPctFmt0, a);
        TextFmt_Printf(second, 10, g_CityFacA_FortifyPctFmt1, b);
        r = *(CityFacA_Resource_021276CC **)(self + 12);
        format = r->table->text(r, 16);
        TextFmt_Printf(g_CityFacA_FortifyResultBuf, 256, format, name, first, second);
        return g_CityFacA_FortifyResultBuf;
    }
    return 0;
}
