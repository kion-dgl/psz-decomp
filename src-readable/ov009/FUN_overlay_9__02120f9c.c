// FUN_overlay_9__02120f9c - readable. matched: src/ov009/FUN_overlay_9__02120f9c.c
/* Construct the global option-menu controller singleton and register its static destructor at exit. */
#include "psz_ov009.h"

void OptionMenu_StaticInit(void)
{
    OptionMenu_ControllerCtor(OV_VPTR(g_OptionMenu_Controller));
    crt_register_atexit(OV_VPTR(g_OptionMenu_Controller), OV_VPTR(g_OptionMenu_ControllerDtorThumb),
                        OV_VPTR(g_OptionMenu_AtExitNode));
}
