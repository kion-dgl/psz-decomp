// FUN_overlay_12__0212d8d4 - readable. matched: src/ov012/FUN_overlay_12__0212d8d4.c
/* Construct the unlock notification popup, copy records, and play fanfare SE. */
#define OV_SELF_0212D8D4
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void *CityFacB_UnlockPopup_Ctor(Obj_0212d8d4 *self, void *parent, const void *record) {
    char *state=OV_CPTR(self);
    CityFac_Task_Ctor(state,parent,0);
    *OV_U32PTR(state)=OV012B_SYM_U32(g_CityFacB_UnlockPopupVtbl);
    *OV_S32PTR((state+64))=0;
    *OV_S32PTR((state+68))=-1;
    *OV_S32PTR((state+72))=0;
    *OV_S32PTR((state+76))=0;
    *OV_S32PTR((state+80))=0;
    CityFacB_UnlockPopup_CopyProgress(state+84,record);
    if(!CityFacB_UnlockPopup_AdvanceCategory(state)) {
        *OV_S32PTR((state+64))=2;
        CityFac_Task_RequestClose(state,1);
    } else {
        self->v14();
        StageAudio_PlayCue(6,7,0,0,-1);
    }
    return state;
}

#ifdef __cplusplus
}
#endif
