// FUN_overlay_18__02121740 - readable. matched: src/ov018/FUN_overlay_18__02121740.c
/* Return the soft keyboard's close status (0 active, 1 confirmed, 2 cancelled). */
#define OV_SELF_02121740
#include "psz_ov018.h"

unsigned int WirelessMenu_KbGetCloseStatus(char *kb)
{
    return OV_U32_AT(kb, 168);
}
