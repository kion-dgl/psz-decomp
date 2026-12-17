// FUN_overlay_12__0212350c - readable. matched: src/ov012/FUN_overlay_12__0212350c.c
/* Lazily initialize and return the screen rectangle table for a keyboard page. */
#define OV_SELF_0212350C
#define OV012A_V_G_CITYFACA_SOFTKBDSINGLETON_1
#include "psz_ov012_a.h"

void *CityFacA_SoftKbdGetKeyRect(CityFacA_Kb_0212350C *self, int idx) {
    void *out_result = 0;
    if (self->flag94 == 0) {
        int pi = self->page_idx;
        if (pi >= 0 && pi < 2) {
            CityFacA_Page_0212350C *pg = &self->pages[pi];
            if (idx >= 0 && idx < 4)
                out_result = pg->arr[idx];
            else {
                int c = pg->cur;
                out_result = (c >= 0 && c < 4) ? pg->arr[c] : 0;
            }
        }
    }
    if (OV012A_IS_NZ(out_result)) return out_result;
    if ((g_CityFacA_SoftKbdSingleton.b & 1) == 0) {
        g_CityFacA_SoftKbdRectGuard[1] = 0;
        g_CityFacA_SoftKbdRectGuard[2] = 0;
        crt_register_atexit(g_CityFacA_SoftKbdRectTable, CityFacA_SoftKbdExt_RectTblDtor, g_CityFacA_SoftKbdRectStorage);
        g_CityFacA_SoftKbdSingleton.b |= 1;
    }
    return g_CityFacA_SoftKbdRectTable;
}
