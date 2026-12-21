// FUN_overlay_12__02136c44 - readable. matched: src/ov012/FUN_overlay_12__02136c44.c
/* Invoke the dialog's cancel callback on B-button press and close if configured. */
#define OV_SELF_02136C44
#include "psz_ov012_c.h"

int CityFacC_FacDialog_OnCancel(char *self)
{
    int cur_close;
    if (*OV012C_S32PTR((self + 96))> 0) return 0;
    cur_close = *OV012C_S32PTR((self + 100));
    if (g_CityFacC_DialogCancelModeTable[*OV012C_S32PTR((self + 80))].a) {
        CityFacC_VoidFn cb = *(void (**)(void))(self + 92);
        if (cb) cb();
        if (cur_close) CityFacC_FacTask_InvokeDestroy(self);
        return 1;
    }
    return 0;
}
