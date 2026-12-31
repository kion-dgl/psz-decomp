// FUN_overlay_11__02123eb0 - readable. matched: src/ov011/FUN_overlay_11__02123eb0.c
/* Static initializer that constructs the global CharCreate scene instance and registers its atexit destructor. */
#define OV_SELF_02123EB0
#include "psz_ov011.h"

void CharCreate_StaticInitScene(void)
{
    CharCreate_SceneCtor(g_CharCreate_SceneInstance);
    crt_register_atexit(g_CharCreate_SceneInstance, CharCreate_SceneDtor, g_CharCreate_SceneAtExit);
}
