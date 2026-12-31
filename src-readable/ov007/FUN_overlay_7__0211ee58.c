// FUN_overlay_7__0211ee58 - readable. matched: src/ov007/FUN_overlay_7__0211ee58.c
/* Construct the result-screen session singleton, seed its embedded descriptor, and reset tables. */
#define OV_SELF_0211EE58
#include "psz_ov007.h"

void *ResultScreen_SessionCtor(unsigned int *session)
{
    const ResultScreenPair *default_desc = OV_PTR(const ResultScreenPair *, g_ResultScreen_DefaultDescTable + 25);

    session[203] = 0;
    session[204] = 0;
    *OV_PTR(ResultScreenPair *, session + 205) = *default_desc;
    session[207] = 0;
    ResultScreen_ReleaseSubState(session + 203);
    ResultScreen_ResetSession(session);
    return session;
}
