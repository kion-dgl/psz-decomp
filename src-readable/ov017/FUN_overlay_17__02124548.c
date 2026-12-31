// FUN_overlay_17__02124548 - readable. matched: src/ov017/FUN_overlay_17__02124548.c
/* Script command IsOnline(): push whether the current session is in online/multiplayer mode. */
#define OV_SELF_02124548
#include "psz_ov017.h"

void StoryCmd_IsOnline(void *vm)
{
    unsigned int is_online = G8NetMode_IsMultiplayer(OV_VPTR(OV_U32(g_StoryEvent_NetModeState)));

    StoryScript_PushInt(vm, is_online);
}
