// FUN_overlay_13__0211f92c - readable. matched: src/ov013/FUN_overlay_13__0211f92c.c
/* Destroy the lobby scene core's embedded menu holder and return the core pointer. */
#define OV_SELF_0211f92c
#include "psz_ov013.h"

MpLobbySceneCore *MpLobby_DtorSceneCore(MpLobbySceneCore *core)
{
    MpLobby_CleanupMenuHolder(&core->holder);
    return core;
}
