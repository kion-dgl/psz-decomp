// FUN_overlay_7__0211e664 - readable. matched: src/ov007/FUN_overlay_7__0211e664.c
/* Mark pending input toggle flag B in the global result-screen state. */
#define OV_SELF_0211E664
#include "psz_ov007.h"

void ResultScreen_RequestToggleFlagB(void)
{
    g_ResultScreen_InputFlags[10] = 1;
}
