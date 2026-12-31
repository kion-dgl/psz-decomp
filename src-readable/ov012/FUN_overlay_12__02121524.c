// FUN_overlay_12__02121524 - readable. matched: src/ov012/FUN_overlay_12__02121524.c
/* Construct the guild counter scene, BG holders, quest list, and detail canvas. */
#define OV_SELF_02121524
#define OV012A_V_G_CITYFACA_SHAREDFACILITYCTX_1
#define OV012A_V_MSGMGR_LOADBANK_1
#define OV012A_V_CITYFACA_DIALOGBASE_CTOR_1
#include "psz_ov012_a.h"

int *CityFacA_GuildSceneCtor(int *self)
{
    void *mgr;

    CityFacA_DialogBase_Ctor(self, *(void * *)g_CityFacA_SharedFacilityCtx, 0);
    self[0] = ((unsigned int)g_CityFacA_GuildSceneVtbl);
    CityFacA_GuildBgHolderCtor(OV_CPTR(self) + 64);
    CityFacA_QuestListMenuCtor(OV_CPTR(self) + 72);
    CityFacA_QuestDetailCanvasCtor(OV_CPTR(self) + 3124);
    self[803] = 0;
    self[804] = -1;
    self[805] = -1;
    self[806] = 0;
    self[807] = 0;
    self[808] = 0;
    self[809] = 0;
    self[810] = -1;
    self[811] = -1;
    self[812] = -1;
    self[813] = -1;
    self[814] = G8NetMode_IsHost(OV_CVPTR(g_GameConfig));
    self[815] = OV_BOOL_TEST((QuestSave_GetModeState()[2] >= 0));
    mgr = Gp2_MsgMgrGetInstance();
    if (mgr)
        self[813] = MsgMgr_LoadBank(mgr, OV_CVPTR(g_CityFacA_GuildMsgBankPath), 16);
    self[804] = 0;
    CityFacA_QuestDetailSetMode(OV_CPTR(self) + 3124, OV_CPTR(self) + 72);
    return self;
}
