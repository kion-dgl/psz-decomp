// FUN_overlay_5__0211e9e4 - readable. matched: src/ov005/FUN_overlay_5__0211e9e4.c
/* Static initializer for ov005: construct the global boot-logos instance and register its destructor. */
#define OV_BOOT_ATEXIT_VOID
#include "psz_ov_boot.h"

void BootLogos_StaticInit(void)
{
    BootLogos_Ctor(OV_VPTR(g_BootLogos_Instance));
    OvBoot_RegisterAtExit(OV_VPTR(g_BootLogos_Instance),
                          OV_VPTR(g_BootLogos_DtorThumb),
                          OV_VPTR(g_BootLogos_AtExitNode));
}
