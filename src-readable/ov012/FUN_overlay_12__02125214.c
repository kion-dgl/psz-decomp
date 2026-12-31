// FUN_overlay_12__02125214 - readable. matched: src/ov012/FUN_overlay_12__02125214.c
/* Drive the Password Machine state machine, soft keyboard input, and dialogs. */
#define OV_SELF_02125214
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#define OV012A_V_SCREENFADE_START_1
#include "psz_ov012_a.h"

int CityFacA_PassMachineUiUpdate(int *self)
{
    int *child;
    CityFacA_PassMachineDrawFrame(self);
    switch(self[1]){
    case 0:
        child=OV_PTR(int *, self[10]);if(child)child[24]|=4;
        CityFacA_SoftKbdProcessInput(CityFacA_SoftKbdGetInstance());
        if(CityFacA_PassMachineIsKbdCancel(self))CityFacA_PassMachineSetState(self,9);
        else if(CityFacA_PassMachineIsKbdSubmit(self)){
            CityFacA_SoftKbdCopyWideText(CityFacA_SoftKbdGetInstance(),self+12,8);
            self[16]=CityFacA_PassMachineVerifyCode(self);CityFacA_PassMachineSetState(self,1);
        }
        break;
    case 1:
        if(self[16]>=0){
            if(self[16]==20){
                if(self[18]){StageAudio_PlayCue(0,23,0,0,-1);CityFacA_PassMachineSetState(self,8);}
                else{CityFacA_PassMachinePlayOpenSfx(self);CityFacA_PassMachineSetState(self,0);}
            }else CityFacA_PassMachineSetState(self,2);
            return 0;
        }else{
            CityFacA_PassMachinePlayOpenSfx(self);
            if(self[10]&&CityFacA_DialogBoxPollConfirm(OV_VPTR(self[10]))>=0)CityFacA_PassMachineSetState(self,0);
        }
        break;
    case 2:
        if(!CityFacA_PassMachineIsRedeemed(self)){CityFacA_PassMachineSetState(self,3);return 0;}
        else{
            CityFacA_PassMachinePlayOpenSfx(self);
            if(self[10]&&CityFacA_DialogBoxPollConfirm(OV_VPTR(self[10]))>=0)CityFacA_PassMachineSetState(self,0);
        }
        break;
    case 3:
        if(CityFacA_PassMachineHasRewardSpace(self)){
            CityFacA_PassMachineGrantReward(self);StageAudio_PlayCue(0,23,0,0,-1);CityFacA_PassMachineSetState(self,4);return 0;
        }else{
            CityFacA_PassMachinePlayOpenSfx(self);
            if(self[10]&&CityFacA_DialogBoxPollConfirm(OV_VPTR(self[10]))>=0)CityFacA_PassMachineSetState(self,0);
        }
        break;
    case 4:
        if(self[10]&&CityFacA_DialogBoxPollConfirm(OV_VPTR(self[10]))>=0){
            if(SaveMgr_StartSlotRead(EquipBag_GetInstance()))CityFacA_PassMachineSetState(self,5);
            else CityFacA_PassMachineSetState(self,7);
        }
        break;
    case 5:
        child=OV_PTR(int *, self[10]);
        if(child){child[24]|=4;if(!Gp3_SaveMgrIsBusy(EquipBag_GetInstance()))CityFacA_PassMachineSetState(self,6);}
        break;
    case 6:
        if(self[10]&&CityFacA_DialogBoxPollConfirm(OV_VPTR(self[10]))>=0)CityFacA_PassMachineSetState(self,0);
        break;
    case 7:
        if(self[10]&&CityFacA_DialogBoxPollConfirm(OV_VPTR(self[10]))>=0)CityFacA_PassMachineSetState(self,9);
        break;
    case 8:
        if(self[10]&&CityFacA_DialogBoxPollConfirm(OV_VPTR(self[10]))>=0)CityFacA_PassMachineSetState(self,9);
        break;
    case 9:
        ScreenFade_Start(0,2,0);return 1;
    }
    return 0;
}
