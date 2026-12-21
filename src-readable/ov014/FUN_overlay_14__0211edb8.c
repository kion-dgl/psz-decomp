// FUN_overlay_14__0211edb8 - readable. matched: src/ov014/FUN_overlay_14__0211edb8.c
/* Return the keyboard close status (0 = active, 1 = confirmed, 2 = cancelled). */
#define OV_SELF_0211EDB8
#include "psz_ov014.h"

unsigned int MainMenu_KbGetCloseStatus(MainMenuKb *kb)
{
    return kb->close_status;
}
