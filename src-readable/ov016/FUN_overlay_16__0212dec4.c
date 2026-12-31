// FUN_overlay_16__0212dec4 - readable. matched: src/ov016/FUN_overlay_16__0212dec4.c
/* Static initializer constructing the MoviePlayer singleton and registering its atexit destructor. */
#define OV_SELF_0212DEC4
#include "psz_ov016.h"

void MoviePlayer_StaticInit(void)
{
    MoviePlayer_Ctor(OV_VPTR(g_MoviePlayer_Instance));
    crt_register_atexit(OV_VPTR(g_MoviePlayer_Instance), OV_VPTR(g_MoviePlayer_DtorThumb), OV_VPTR(g_MoviePlayer_AtExitNode));
}
