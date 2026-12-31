// FUN_overlay_12__02125d80 - readable. matched: src/ov012/FUN_overlay_12__02125d80.c
/* Construct a modal dialog box with custom coordinates and palette patches. */
#define OV_SELF_02125D80
#define OV012A_V_G_CITYFACA_DIALOGBOXVTBL_1
#define OV012A_V_MEM_FILLZEROBYTES_1
#define OV012A_ARM_MEM_FILLZEROBYTES
#define OV012A_V_CITYFACA_OAMPATCH_APPLYRECORDS_1
#include "psz_ov012_a.h"

void *CityFacA_DialogBoxCtorCustom(struct CityFacA_Self_5d80_02125D80 *self, void *resource, int handle, unsigned short a, unsigned short b, void *parent) {
    CityFacA_Records_5d80_02125D80 records;
    int i;
    CityFacA_DialogBase_Ctor(self, parent, 0);
    self->vtbl = g_CityFacA_DialogBoxVtbl;
    self->field_40 = 0;
    self->field_54 = -1;
    self->field_58 = 0;
    self->resource = resource;
    self->field_60 = 0;
    self->handle = handle;
    self->a = a;
    self->b = b;
    for (i = 0; i < 4; i++) self->arr[i] = -1;
    Mem_FillZeroBytes(self->buf, 0, 256);
    records = g_CityFacA_DialogCustomCfg;
    records.h2 = self->a;
    records.h6 = self->b;
    CityFacA_OamPatch_SetupPalette(&records, self->handle, 2);
    CityFacA_OamPatch_ApplyRecords(g_CityFacA_DialogCustomPal, 32);
    return self;
}
