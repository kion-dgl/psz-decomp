// FUN_overlay_12__02130e84 - readable. matched: src/ov012/FUN_overlay_12__02130e84.c
/* Construct the title list viewer and gather earned titles into the scroll table. */
#define OV_SELF_02130E84
#include "psz_ov012_c.h"

void *CityFacC_TitleList_Ctor(unsigned char *self, void *parent)
{
    char *cur_mgr;
    int *table, i;
    CityFacC_FacTask_Ctor(self, parent, 0);
    *OV012C_VPPTR(self)= g_CityFacC_TitleListVtable;
    *OV012C_S32PTR((self + 64))= 0;
    *OV012C_S32PTR((self + 68))= 0;
    *OV012C_S32PTR((self + 72))= 0;
    *OV012C_S32PTR((self + 76))= 0;
    CityFacC_ScrollList_Reset(self + 880);
    *OV012C_S32PTR((self + 896))= 1;
    table = CityFacC_CatalogData_GetTitleTable(OV012C_U32PTR((self + 76)));
    cur_mgr = PlayRecord_GetActive();
    for (i = 0; i < 100; i++) {
        if (TitleFlag_IsSet(i, cur_mgr + 10)) {
            *OV012C_S32PTR((self + 80 + 8 * (*OV012C_S32PTR((self + 68)))))= i;
            *OV012C_S32PTR((self + 84 + 8 * (*OV012C_S32PTR((self + 68)))))= 1;
            (*OV012C_S32PTR((self + 68)))++;
            (*OV012C_S32PTR((self + 72)))++;
        } else if (table[i] > 0 && TitleFlag_IsSet(table[i], cur_mgr + 10)) {
            *OV012C_S32PTR((self + 80 + 8 * (*OV012C_S32PTR((self + 68)))))= i;
            *OV012C_S32PTR((self + 84 + 8 * (*OV012C_S32PTR((self + 68)))))= 0;
            (*OV012C_S32PTR((self + 68)))++;
        }
    }
    CityFacC_ScrollList_Init(self + 880, *OV012C_S32PTR((self + 68)), 3, 0);
    CityFacC_FacTask_StartFadeOut(self, 1);
    return self;
}
