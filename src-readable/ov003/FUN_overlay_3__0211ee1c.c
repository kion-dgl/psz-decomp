// FUN_overlay_3__0211ee1c - readable. matched: src/ov003/FUN_overlay_3__0211ee1c.c
/* Construct the global NetConn context singleton and register its destructor at overlay exit. */
#include "psz_ov003.h"

void NetConn_StaticInit(void)
{
    NetConn_Ctor(&g_NetConn_Instance);
    crt_register_atexit(&g_NetConn_Instance, g_NetConn_DtorThumb, g_NetConn_AtExitNode);
}
