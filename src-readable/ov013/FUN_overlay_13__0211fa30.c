// FUN_overlay_13__0211fa30 - readable. matched: src/ov013/FUN_overlay_13__0211fa30.c
/* Construct the static lobby scene core instance and register its atexit destructor. */
#define OV_SELF_0211fa30
#include "psz_ov013.h"

void MpLobby_StaticInit(void)
{
    MpLobby_CtorSceneCore(&g_MpLobby_SceneCore);
    crt_register_atexit(&g_MpLobby_SceneCore, MpLobby_DtorSceneCore, &g_MpLobby_State);
}
