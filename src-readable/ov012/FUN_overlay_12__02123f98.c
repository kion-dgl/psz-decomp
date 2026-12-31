// FUN_overlay_12__02123f98 - readable. matched: src/ov012/FUN_overlay_12__02123f98.c
/* Release the previous page palette/graphic and load the newly selected page. */
#define OV_SELF_02123F98
#define OV012A_V_G_CITYFACA_SOFTKBDPAGEPALTBL_1
#include "psz_ov012_a.h"

void CityFacA_SoftKbdSwitchPageGfx(char *self, unsigned old_page, unsigned new_page) {
    const char *name = 0;
    void *dir;
    if (new_page == old_page)
        return;
    if (name == 0)
        return;
    if (OV012A_DEREF_S32(self + 248) != -1) {
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(), self + 248);
        OV012A_DEREF_S32(self + 248) = -1;
    }
    dir = g_CityFacA_SoftKbdPagePalTbl[0];
    Res2d_LoadIndexedPalette(G2dResMgr_GetInstance(), dir, 2);
    OV012A_DEREF_S32(self + 248) = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), 0, dir, 2);
}
