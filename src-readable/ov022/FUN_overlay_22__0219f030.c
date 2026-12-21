// FUN_overlay_22__0219f030 - readable. matched: src/ov022/FUN_overlay_22__0219f030.c
/* Invoke the global stage camera controller to switch arena camera mode. */
#define OV_SELF_0219F030
#include "psz_ov022.h"

int BossMech_SetArenaCameraMode(int mode)
{
    void **cam_mgr = OV_PTR(void **, g_StageCameraMgr);
    if (cam_mgr) {
        void *cam_ctrl = cam_mgr[23];
        if (cam_ctrl) {
            BOSSMECH_VCALL1_INT(cam_ctrl, 21, mode);
            return 1;
        }
    }
    return 0;
}
