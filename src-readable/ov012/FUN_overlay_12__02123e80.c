// FUN_overlay_12__02123e80 - readable. matched: src/ov012/FUN_overlay_12__02123e80.c
/* Configure BG planes, load soft-keyboard graphics/palettes, and clear VRAM. */
#define OV_SELF_02123E80
#define OV012A_V_G_CITYFACA_SOFTKBDRECTGUARD_1
#define OV012A_V_AT1_MI_CPUFILLFAST_3
#define OV012A_ARM_AT1_MI_CPUFILLFAST
#define OV012A_V_G2DBGLAYER_LOADSYNC_1
#define OV012A_V_CITYFACA_SOFTKBDGETCURSOROFFSETY_1
#include "psz_ov012_a.h"

#pragma opt_propagation off
void CityFacA_SoftKbdLoadAssets(char *self) {
    unsigned bits; int a, b;
    void *resource; int i;
    unsigned width; CityFacA_Config_02123E80 cfg;

    a = 4; b = 4;
    bits = (OV_REG_DISPCNT_MAIN & 0x1f00) >> 8;
    OV_REG_DISPCNT_MAIN = (OV_REG_DISPCNT_MAIN & 0xffffe0ff) | ((bits | 8) << 8);
    OV012A_REG_BG3CNT_SUB = (unsigned short)((b << 2) | ((a << 8) | (0x80 | (OV012A_REG_BG3CNT_SUB & 0x43))));

    { void *q = self + 172; void *p = g_CityFacA_SoftKbdRectGuard; G2dBgLayer_LoadSync(q, p, 7, 4, 4); }
    resource = g_CityFacA_SoftKbdPagePalTbl;
    i = 0;
    do {
        int off;
        int handle;
        if (OV012A_DEREF_U32(self) == 1) {
            off = i << 2;
            handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), OV012A_DEREF_VPTR(OV_CPTR(g_CityFacA_SoftKbdBgNames) + off), resource, 2);
        } else {
            off = i << 2;
            handle = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), OV012A_DEREF_VPTR(OV_CPTR(g_CityFacA_SoftKbdAssetIds) + off), resource, 2);
        }
        OV012A_DEREF_S32(self + off + 236) = handle;
        i++;
    } while (i < 4);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 0x800);

    width = OV012A_DEREF_U32(self + 144) * 10 + 8;
    cfg = g_CityFacA_SoftKbdPlttIds;
    cfg.w[1] = width;
    cfg.w[3] = CityFacA_SoftKbdGetCursorOffsetY(self) + 90;
    TextCanvas_InitFromDesc(self + 176, &cfg);
    TextBoxCanvas_ClearSurface(self + 176, 0);

    if (OV012A_DEREF_U32(self) == 3 && OV012A_DEREF_VPTR(self + 256) == 0) {
        void *extra = psz_new(8);
        if (extra) extra = G8SoundSubHandler_Init(extra);
        OV012A_DEREF_VPTR(self + 256) = extra;
    }
}
