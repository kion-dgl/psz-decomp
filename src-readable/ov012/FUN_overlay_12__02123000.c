// FUN_overlay_12__02123000 - readable. matched: src/ov012/FUN_overlay_12__02123000.c
/* Construct the soft-keyboard manager, text buffers, BG holders, and fade state. */
#define OV_SELF_02123000
#define OV012A_V_CRT_CONSTRUCT_ARRAY_3
#define OV012A_ARM_CRT_CONSTRUCT_ARRAY
#define OV012A_ARM_FBMEM_ZEROBYTES
#define OV012A_V_PSZ_NEW_1
#include "psz_ov012_a.h"

char *CityFacA_SoftKbdCtor(char *self, unsigned int *config) {
    void *child; int i;
    int id; int wide;

    OV012A_DEREF_U32(self) = config[0];
    OV012A_DEREF_U32(self + 4) = config[1];
    OV012A_DEREF_U32(self + 8) = 0;
    crt_construct_array(self + 12, 2, 24, CityFacA_SoftKbdPageSlotCtor, CityFacA_SoftKbdExt_PageSlotDtor);
    CityFacA_SoftKbdPageSlotCtor(self + 60);
    CityFacA_KeyGridAlloc(self + 84, 2, 1, g_CityFacA_SoftKbdCanvasDesc);
    crt_construct_array(self + 96, 2, 20, CityFacA_SoftKbdExt_PageSlotDefaultCtor, CityFacA_SoftKbdExt_CursorDtorNoFree);
    OV012A_DEREF_U32(self + 136) = 0;
    OV012A_DEREF_U32(self + 140) = 0;
    OV012A_DEREF_U32(self + 144) = (unsigned int)g_CityFacA_SoftKbdEmptyStr[OV012A_DEREF_U32(self)][0];
    OV012A_DEREF_U32(self + 148) = 0;
    OV012A_DEREF_U32(self + 152) = 0;
    OV012A_DEREF_U32(self + 156) = 2;
    OV012A_DEREF_U16(self + 160) = 0;
    OV012A_DEREF_U16(self + 162) = 0;
    OV012A_DEREF_U32(self + 164) = 0;
    OV012A_DEREF_U32(self + 168) = 0;
    G2dBgLayer_Ctor(self + 172);
    PaletteFade_Ctor(self + 176);
    FbMem_ZeroBytes(self + 236, 16);
    OV012A_DEREF_U16(self + 252) = 0;
    OV012A_DEREF_U16(self + 254) = 0;
    OV012A_DEREF_U32(self + 256) = 0;
    child = psz_new(120);
    if (child)
        child = CityFacA_SoftKbdLayoutCtor(child);
    OV012A_DEREF_VPTR(self + 8) = child;
    wide = 0;
    if (OV012A_DEREF_U32(self) <= 3 && ((1U << OV012A_DEREF_U32(self)) & 11))
        wide = 1;
    if (wide == 0) {
        OV012A_DEREF_U32(self + 136) = 0;
        OV012A_DEREF_VPTR(self + 140) = psz_new_array(OV012A_DEREF_U32(self + 144) + 1);
        AT1_MI_CpuFill8(OV012A_DEREF_VPTR(self + 140), 0, OV012A_DEREF_U32(self + 144) + 1);
    } else {
        OV012A_DEREF_U32(self + 140) = 0;
        OV012A_DEREF_VPTR(self + 136) = psz_new_array((OV012A_DEREF_U32(self + 144) + 1) * 2);
        AT1_MI_CpuFill16(0, OV012A_DEREF_VPTR(self + 136), (OV012A_DEREF_U32(self + 144) + 1) * 2);
    }
    CityFacA_SoftKbdCursorReset(self + 96, 11, 5);
    CityFacA_SoftKbdCursorReset(self + 116, 2, 1);
    OV012A_DEREF_U32(self + 152) = 0;
    for (i = 0; i < 2; i++) {
        id = g_CityFacA_SoftKbdEmptyStr[OV012A_DEREF_U32(self)][i + 1];
        CityFacA_SoftKbdGetPageDims(OV012A_DEREF_VPTR(self + 8), self + 12 + 24 * (unsigned int)i, id);
        if (id != -1 && id == OV012A_DEREF_S32(self + 4))
            OV012A_DEREF_S32(self + 152) = i;
    }
    OV012A_DEREF_VPTR(self + 60) = self + 84;
    CityFacA_SoftKbdLoadAssets(self);
    return self;
}
