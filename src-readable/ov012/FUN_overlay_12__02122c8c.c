// FUN_overlay_12__02122c8c - readable. matched: src/ov012/FUN_overlay_12__02122c8c.c
/* Build the soft-keyboard page grids and populate all keycode mappings. */
#define OV_SELF_02122C8C
#define OV012A_V_FBMEM_ZEROBYTES_1
#include "psz_ov012_a.h"

CityFacA_Obj_02122C8C *CityFacA_SoftKbdLayoutCtor(CityFacA_Obj_02122C8C *self) {
    CityFacA_TableSet_02122C8C tables;
    int page, x, y, i;
    FbMem_ZeroBytes(self->maps, 24);
    FbMem_ZeroBytes(self->subs, 96);
    tables = g_CityFacA_SoftKbdPage0Keys;
    for (page = 0; page < 6; page++) {
        void *map = psz_new(12);
        if (map)
            map = CityFacA_KeyGridAlloc(map, 11, 5, 0);
        self->maps[page] = map;
        for (x = 0; x < 11; x++) {
            for (y = 0; y < 5; y++) {
                if (x < 10) {
                    unsigned key = (unsigned short)(10 * y + x);
                    if ((int)key >= g_CityFacA_SoftKbdPageSizes[page])
                        key = 0xFFFF;
                    CityFacA_KeyGridSetCell(self->maps[page], x, y, key);
                } else
                    CityFacA_KeyGridSetCell(self->maps[page], x, y, g_CityFacA_SoftKbdPage1Keys[page][y]);
            }
        }
        for (i = 0; i < 4; i++) {
            unsigned *item = OV_PTR(unsigned *, psz_new(8));
            if (item) {
                item[0] = tables.p[page][i];
                item[1] = g_CityFacA_SoftKbdPageSizes[page];
            }
            self->subs[page][i] = item;
        }
    }
    return self;
}
