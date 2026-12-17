// FUN_overlay_12__02132500 - readable. matched: src/ov012/FUN_overlay_12__02132500.c
/* Construct the shop item list panel, initialize all 4 tab buffers, and apply settings. */
#define OV_SELF_02132500
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CityFacC_ShopList_Ctor(int *self, void *owner, const Settings *settings, int activate, int fifth, int sixth)
{
    char *entry, *end;
    CityFacC_FacTask_Ctor(self, owner, 0);
    self[0] = (int)g_CityFacC_ShopListVtable;
    *(Settings *)(self + 16) = *settings;
    self[23] = 0; self[24] = 0;
    CityFacC_ScrollList_Reset(self + 25);
    self[29] = 0; self[30] = 1; self[31] = sixth; self[32] = fifth; self[33] = 1;
    self[34] = 0; self[35] = 0; self[36] = 0; self[37] = 0; self[38] = 0; self[39] = 0; self[40] = 0;
    self[41] = 0; self[42] = 0; self[43] = 0; self[44] = 0; self[45] = 0; self[46] = 0;
    FbMem_ZeroBytes(self + 47, 8);
    entry = OV_CPTR(self)+ 196;
    end = OV_CPTR(self)+ 16244;
    do {
        CityFacC_ShopList_InitTabBuffer(entry);
        entry += 4012;
    } while (entry < end);
    self[47] = 0; self[48] = 0;
    switch (settings->word[3]) {
    case 0:
        self[37] = 50; self[38] = 69; self[39] = 150; self[40] = 70;
        break;
    case 1:
        self[37] = 30; self[38] = 69; self[39] = 170; self[40] = 70;
        break;
    }
    self[41] = (unsigned)self[37] - 21u;
    self[42] = self[38];
    if (!activate) CityFacC_FacTask_StartFadeOut(self, 1);
    else ((Obj_2500 *)self)->v14();
    return self;
}

#ifdef __cplusplus
}
#endif
