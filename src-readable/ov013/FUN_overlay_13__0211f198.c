// FUN_overlay_13__0211f198 - readable. matched: src/ov013/FUN_overlay_13__0211f198.c
/* Return nonzero when the active network session allows at least two peers. */
#define OV_SELF_0211f198
#include "psz_ov013.h"

int MpLobby_HasEnoughPeers(void)
{
    return NetSession_GetMaxPeerCount() >= 2;
}
