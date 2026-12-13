// FUN_overlay_12__02129708 - readable. matched: src/ov012/FUN_overlay_12__02129708.c
/* Advance the Storage Meseta panel save-commit and prompt state machine. */
#define OV_SELF_02129708
#include "psz_ov012_b.h"

int CityFacB_StorageMesetaPanel_StepWorkflow(int *self)
{
    int ready = OV_BOOL_TEST((g_CityFacB_MesetaPromptPtr == 0));

    switch (self[3]) {
    case 0:
        if (ready && CityFacB_StorageMesetaPanel_NeedsSave(self)) {
            ready = 0;
            self[3] = 1;
        }
        break;
    case 1:
        if ((self[1] == 0) ? SaveMgr_StartSlotWrite(EquipBag_GetInstance()) : SaveMgr_StartSlotRead(EquipBag_GetInstance())) {
            CityFacB_StorageMesetaPanel_OpenSavePrompt(self, 1);
            self[3] = 2;
        } else {
            CityFacB_StorageMesetaPanel_OpenSavePrompt(self, 3);
            self[3] = 3;
        }
        return 0;
    case 2:
        if (self[8]) {
            (OV_S32PTR(self[8]))[24] |= 4;
            if (!Gp3_SaveMgrIsBusy(EquipBag_GetInstance())) {
                self[6] = 0;
                CityFacB_StorageMesetaPanel_OpenSavePrompt(self, 4);
                return 1;
            }
        }
        return 0;
    case 3:
        if (self[8] && CityFac_Prompt_PollInput(OV_VPTR(self[8])) >= 0)
            return 1;
        return 0;
    case 4:
        if (self[8] && CityFac_Prompt_PollInput(OV_VPTR(self[8])) >= 0)
            return 1;
        return 0;
    }
    return ready;
}
