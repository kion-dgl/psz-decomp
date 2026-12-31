// FUN_overlay_16__0212de98 - readable. matched: src/ov016/FUN_overlay_16__0212de98.c
/* Static initializer constructing the movie scene state and credits singleton with atexit teardown. */
#define OV_SELF_0212DE98
#include "psz_ov016.h"

void MovieScene_StaticInit(void)
{
    MovieSceneState_Ctor(OV_VPTR(g_MovieScene_State));
    MovieCredits_Ctor(OV_VPTR(g_MovieCredits_Instance));
    crt_register_atexit(OV_VPTR(g_MovieCredits_Instance), OV_VPTR(g_MovieCredits_DtorThumb), OV_VPTR(g_MovieCredits_AtExitNode));
}
