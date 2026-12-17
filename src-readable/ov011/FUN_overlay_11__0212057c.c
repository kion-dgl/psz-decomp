// FUN_overlay_11__0212057c - readable. matched: src/ov011/FUN_overlay_11__0212057c.c
/* Evaluate an RGB555 vertex-color keyframe track at fixed-point frame time with optional looping. */
#define OV_SELF_0212057C
#include "psz_ov011.h"

unsigned short CharCreate_AnimEvalRgb555Keys(unsigned char *player, const CharCreateAnimRgb555Key *keys,
                                             int key_count, int frame_fx)
{
    const CharCreateAnimRgb555Key *last_key = (keys + key_count) - 1;
    const CharCreateAnimRgb555Key *next_key;
    const CharCreateAnimRgb555Key *prev_key;
    int last_frame = last_key->frame;

    if (frame_fx >= (last_frame << 12)) {
        if (OV_S32_AT(player, 0x2ba0) == 2) {
            int first_frame = keys[0].frame;
            int loop_span = (last_frame - first_frame) << 12;
            frame_fx -= (last_frame << 12);
            if (frame_fx >= loop_span)
                frame_fx %= loop_span;
            frame_fx += (first_frame << 12);
        } else
            return last_key->value;
    }
    OV_S32_AT(player, 0x2ba4) = 1;
    if (frame_fx <= (keys[0].frame << 12))
        return keys[0].value;
    next_key = keys + 1;
    while (frame_fx >= (next_key->frame << 12))
        next_key++;
    prev_key = next_key - 1;
    if (!prev_key->interp)
        return prev_key->value;
    {
        int prev_frame = prev_key->frame;
        return CharCreate_AnimLerpRgb555(player, prev_key->value, next_key->value,
                                         frame_fx - (prev_frame << 12),
                                         (next_key->frame - prev_frame) << 12);
    }
}
