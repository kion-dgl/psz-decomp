// FUN_overlay_7__0211e658 - readable. matched: src/ov007/FUN_overlay_7__0211e658.c
/* Mark pending input toggle flag A in the global result-screen state. */
#define OV_SELF_0211E658
#include "psz_ov007.h"

void ResultScreen_RequestToggleFlagA(void)
{
    g_ResultScreen_InputFlags[9] = 1;
}
