// FUN_overlay_10__02121854 - readable. matched: src/ov010/FUN_overlay_10__02121854.c
/* Cancel out of the friend-roster list menu back to the main profile menu. */
#define OV_SELF_02121854
#include "psz_ov010.h"

int WifiMenu_FriendList_Cancel(void *listMenu, WifiMenuEvent *outEvent)
{
    outEvent->type = 6;
    outEvent->kind = 0;
    return 1;
}
