// FUN_overlay_17__02124f64 - readable. matched: src/ov017/FUN_overlay_17__02124f64.c
/* Static initializer: construct the global StoryEventMgr singleton and register its atexit destructor. */
#define OV_SELF_02124F64
#include "psz_ov017.h"

void StoryEventMgr_StaticInit(void)
{
    StoryEventMgr_Ctor(g_StoryEventMgr_Instance);
    crt_register_atexit(g_StoryEventMgr_Instance, g_StoryEventMgr_DtorThumb, g_StoryEventMgr_AtExitNode);
}
