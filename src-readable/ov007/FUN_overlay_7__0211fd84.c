// FUN_overlay_7__0211fd84 - readable. matched: src/ov007/FUN_overlay_7__0211fd84.c
/* Construct the global result-screen session singleton and register its Thumb destructor at exit. */
#define OV_SELF_0211FD84
#include "psz_ov007.h"

void ResultScreen_StaticInit(void)
{
    ResultScreen_SessionCtor(g_ResultScreen_Session);
    crt_register_atexit(g_ResultScreen_Session, g_ResultScreen_DtorThumb, g_ResultScreen_AtExitNode);
}
