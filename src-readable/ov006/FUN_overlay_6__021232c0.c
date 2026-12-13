// FUN_overlay_6__021232c0 - readable. matched: src/ov006/FUN_overlay_6__021232c0.c
/* Static initializer: set default camera vector, construct EndingCredits singleton, register dtor. */
#include "psz_ov006.h"

void EndingCredits_StaticInit(void)
{
    vec3_set(OV_VPTR(g_EndingCredits_DefaultCameraVec), 2048, 6144, 0);
    EndingCredits_Ctor(OV_VPTR(g_EndingCredits_Instance));
    crt_register_atexit(OV_VPTR(g_EndingCredits_Instance),
                        OV_U32(EndingCredits_Dtor),
                        OV_VPTR(g_EndingCredits_AtExitNode));
}
