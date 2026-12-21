// FUN_overlay_4__02129c00 - readable. matched: src/ov004/FUN_overlay_4__02129c00.c
/* Format the current field or city block's minimap texture filename into the global buffer. */
#define OV_SELF_02129C00
#include "psz_ov004.h"

void FieldHud_MinimapFormatAreaPath(void *self, const int *input) {
    int record[5];
    signed char text[12];
    int *p;
    int kind;
    FieldHud_MinimapResetGroups(self, 3);
    if (AreaKey_IsValid(input)) {
        SceneLand_NormalizeAreaKey(record, input);
        g_FieldHud_MinimapState[1] = 1;
        p = record;
        AT1_MI_CpuFill8(g_FieldHud_MinimapPathBuf, 0, 31);
        G9StageRec_FormatKey(p, text + 1);
        if (AreaKey_GetCityVariant(p, 0) || p[3] == 4)
            kind = 0;
        else
            kind = p[0];
        text[0] = '0';
        if (AreaKey_GetBlockChar(text, p[1]))
            Upper_Snprintf(g_FieldHud_MinimapPathBuf, 31, g_FieldHud_MinimapFieldFmtA, g_FieldHud_MinimapCityFmt, g_FieldHud_MinimapAreaNames[kind], (int)text[0], g_FieldHud_MinimapFieldFmtB, text + 1);
    }
}
