// FUN_overlay_5__0211e980 - readable. matched: src/ov005/FUN_overlay_5__0211e980.c
/* Destroy the boot-logos controller's two embedded background holders and return self. */
#define OV_BOOT_DTOR_VOID_ZERO
#include "psz_ov_boot.h"

void *BootLogos_Dtor(void *logos)
{
    OvBoot_DestroyArray(logos, 2, 4, OV_PTR(OvBootDtorRetFn, OV_UINT(OvBoot_BgHolderDtor)));
    return logos;
}
