// FUN_overlay_31__0219adb8 - readable. matched: src/ov031/FUN_overlay_31__0219adb8.c
/* Deleting destructor for the Mother Core meteor AI state. */
#define OV_SELF_0219ADB8
#include "psz_ov031.h"

char *BossMother_CoreMeteorDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
