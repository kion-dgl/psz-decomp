// FUN_overlay_7__0211ee94 - readable. matched: src/ov007/FUN_overlay_7__0211ee94.c
/* Destroy the result-screen session singleton by releasing its embedded sub-state at offset 812. */
#define OV_SELF_0211EE94
#include "psz_ov007.h"

void *ResultScreen_SessionDtor(char *session)
{
    ResultScreen_ReleaseSubState(session + 812);
    return session;
}
