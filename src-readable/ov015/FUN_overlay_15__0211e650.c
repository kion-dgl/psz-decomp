// FUN_overlay_15__0211e650 - readable. matched: src/ov015/FUN_overlay_15__0211e650.c
/* Release memory via the registered AOSS deallocator callback. */
#define OV_SELF_0211E650
#include "psz_ov015_a.h"

void WifiPlayA_AossFree(void *arg) { void (*callback)(void *)=OV_PTR(void (*)(void *), OV015A_DEREF_VPTR(g_WifiPlayA_AossFreeCallback)); callback(arg); }
