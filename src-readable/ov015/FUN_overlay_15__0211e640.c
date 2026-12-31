// FUN_overlay_15__0211e640 - readable. matched: src/ov015/FUN_overlay_15__0211e640.c
/* Allocate memory via the registered AOSS allocator callback. */
#define OV_SELF_0211E640
#include "psz_ov015_a.h"

void *WifiPlayA_AossAlloc(unsigned int size) { void *(*callback)(unsigned int)=OV_PTR(void *(*)(unsigned int), OV015A_DEREF_VPTR(g_WifiPlayA_AossCallbacks)); return callback(size); }
