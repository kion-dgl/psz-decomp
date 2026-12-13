// FUN_overlay_15__0213614c - readable. matched: src/ov015/FUN_overlay_15__0213614c.c
/* Destroy the indexed BG0 text canvas record via its cleanup routine. */
#define OV_SELF_0213614C
#include "psz_ov015_b.h"

void WifiPlayB_DestroyBgTextCanvasByIdx(unsigned int index) {
    char *mgr = *OV015B_CPPPTR(OV015B_SYM_U32_0(g_WifiPlayB_TextCanvasMgr));
    OV015B_CALL_VOID_PTR_THUMB(g_WifiPlayB_BgCanvasFreeThumbAddr, mgr + 1552 + 48 * index);
}
