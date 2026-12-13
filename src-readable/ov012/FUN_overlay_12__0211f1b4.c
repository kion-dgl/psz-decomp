// FUN_overlay_12__0211f1b4 - readable. matched: src/ov012/FUN_overlay_12__0211f1b4.c
/* Construct the guild counter quest list menu, sub-widgets, and row pool. */
#define OV_SELF_0211F1B4
#define OV012A_V_G8SOUNDSUBHANDLER_INIT_1
#define OV012A_V_CITYFACA_SHAREDRES_CREATE_1
#include "psz_ov012_a.h"

void *CityFacA_QuestListMenuCtor(int *self) {
    char *p;
    int i;
    self[0] = -1; self[1] = 0; self[2] = 0; self[3] = 0; self[4] = 0;
    self[5] = 0; self[6] = 0; self[7] = 0; self[8] = 0; self[9] = 0;
    G8SoundSubHandler_Init(self + 10);
    self[12] = -1;
    p = OV_CPTR(self) + 52;
    do {
        CityFacA_QuestListSlotReset(p);
        p += 12;
    } while (p < OV_CPTR(self) + 436);
    self[0x6d] = 0;
    p = OV_CPTR(self) + 440;
    do {
        (OV_PTR(int *, p))[0] = -1;
        (OV_PTR(int *, p))[1] = -1;
        p += 8;
    } while (p < OV_CPTR(self) + 696);
    self[0xae] = 0;
    FbMem_ZeroBytes(self + 175, 12);
    p = OV_CPTR(self) + 712;
    do {
        CityFacA_QuestRowItemCtor(p);
        p += 0x120;
    } while (p < OV_CPTR(self) + 3016);
    self[0xbc8 / 4] = 0;
    CityFacA_QuestScrollViewReset(OV_CPTR(self) + 3020);
    self[0xbdc / 4] = 0;
    self[0xbe0 / 4] = 0;
    self[0xbe4 / 4] = 0;
    self[0xbe8 / 4] = 0;
    for (i = 0; i < 8; i++) CityFacA_QuestRowItemClear(OV_CPTR(self) + 712 + i * 0x120);
    for (i = 0; i < 3; i++) self[0xaf + i] = 0;
    CityFacA_OverlayText_Create(0);
    CityFacA_SharedRes_Create(0);
    CityFacA_QuestListLoadIcons(self);
    if (!g_CityFacA_QuestListInstance) g_CityFacA_QuestListInstance = self;
    return self;
}
