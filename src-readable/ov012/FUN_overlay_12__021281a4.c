// FUN_overlay_12__021281a4 - readable. matched: src/ov012/FUN_overlay_12__021281a4.c
/* Allocate the dialog text canvas and draw the four Storage menu labels. */
#define OV_SELF_021281A4
#include "psz_ov012_b.h"

void CityFacB_DialogCanvas_BuildMenuLabels(void **self, void *resource) {
    Config cfg;
    void *text;
    int y, i;
    if (!self[1]) {
        text = psz_new(60);
        if (text) text = PaletteFade_Ctor(text);
        self[1] = text;
        if (text) {
            cfg = g_CityFacB_StorageCanvasDesc;
            TextCanvas_InitFromDesc(self[1], &cfg);
            TextBoxCanvas_ClearSurface(self[1], 0);
            for (y = 31, i = 0; i < 4; i++, y += 17)
                TextLayer_DrawControlStr(self[1], CityFacB_ResBlock_LookupMsg(resource, i), 10, y, 2);
            TextLayer_DrawControlStr(self[1], CityFacB_ResBlock_LookupMsg(resource, 18), 18, 177, 2);
        }
    }
}
