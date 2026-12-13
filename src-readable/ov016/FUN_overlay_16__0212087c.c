// FUN_overlay_16__0212087c - readable. matched: src/ov016/FUN_overlay_16__0212087c.c
/* Return non-zero while frames played is not yet equal to total movie frames. */
#define OV_SELF_0212087C
#include "psz_ov016.h"

int MoviePlayer_IsPlaying(unsigned int *player_words)
{
    return player_words[298] != player_words[299];
}
