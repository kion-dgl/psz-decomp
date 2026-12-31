// FUN_overlay_3__0211ea04 - readable. matched: src/ov003/FUN_overlay_3__0211ea04.c
/* Wait for the confirm button on the result prompt before transitioning to the exit state. */
#include "psz_ov003.h"

void NetConn_WaitConfirmInput(NetConnContext *ctx)
{
    if (Pad_IsRepeatPressed(NETCONN_BTN_A))
        NetConn_SetState(ctx, NETCONN_STATE_EXIT);
}
