// FUN_overlay_12__021260b4 - readable. matched: src/ov012/FUN_overlay_12__021260b4.c
/* Clear the dialog box canvas and render prompt and option control strings. */
#define OV_SELF_021260B4
#include "psz_ov012_a.h"

void CityFacA_DialogBoxDrawText(char *self) {
    CityFacA_Resource_021260B4 *resource = *(CityFacA_Resource_021260B4 **)(self + 92);
    void *surface = resource->table->surface(resource);
    int i, x;
    char *text;
    if (surface) {
        TextBoxCanvas_FillSurfaceRect(surface, 40, 49, 170, 100);
        if (OV012A_DEREF_U32(self + 96) & 2)
            TextLayer_DrawControlStr(surface, self + 100, 48, 60, 2);
        else {
            resource = *(CityFacA_Resource_021260B4 **)(self + 92);
            text = resource->table->text(resource, OV012A_DEREF_S32(self + 84));
            TextLayer_DrawControlStr(surface, text, 48, 60, 2);
        }
        if (OV012A_DEREF_S32(self + 64) <= 4) {
            for (i = 0; i < OV012A_DEREF_S32(self + 64); i++) {
                int count;
                resource = *(CityFacA_Resource_021260B4 **)(self + 92);
                text = resource->table->text(resource, (OV_PTR(int *, self + 68))[i]);
                x = (int)(128u - ((PSZ_StrNLen(text, 32) * 10u) >> 1)) + 10;
                count = OV012A_DEREF_S32(self + 64);
                if (count == 1) TextLayer_DrawControlStr(surface, text, x, 122, 2);
                else if (count == 2) TextLayer_DrawControlStr(surface, text, x, g_CityFacA_DialogLayoutCfg[count + i], 2);
                else TextLayer_DrawControlStr(surface, text, x, g_CityFacA_DialogLayoutCfg[i], 2);
            }
        }
    }
}
