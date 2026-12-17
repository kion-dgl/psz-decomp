// FUN_overlay_12__02136bec - readable. matched: src/ov012/FUN_overlay_12__02136bec.c
/* Invoke the confirm or cancel callback for the selected dialog choice and close if configured. */
#define OV_SELF_02136BEC
#include "psz_ov012_c.h"

int CityFacC_FacDialog_OnConfirm(char *self)
{
    int cur_close;
    CityFacC_VoidFn callback;
    if (*OV012C_S32PTR((self + 96))> 0) return 0;
    cur_close = *OV012C_S32PTR((self + 100));
    if (g_CityFacC_DialogConfirmModeTable[*OV012C_S32PTR((self + 80))].active) {
        if (*OV012C_S32PTR((self + 64))== 1) {
            *OV012C_S32PTR((self + 60))= 0;
            callback = *(void (**)(void))(self + 92);
            if (callback) callback();
        } else {
            *OV012C_S32PTR((self + 60))= *OV012C_S32PTR((self + 104));
            callback = *(void (**)(void))(self + 88);
            if (callback) callback();
        }
        if (cur_close) CityFacC_FacTask_InvokeDestroy(self);
        return 1;
    }
    return 0;
}
