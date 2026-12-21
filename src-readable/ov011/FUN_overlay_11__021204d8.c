// FUN_overlay_11__021204d8 - readable. matched: src/ov011/FUN_overlay_11__021204d8.c
/* Evaluate a scalar keyframe track at fixed-point frame time with optional looping and linear interpolation. */
#define OV_SELF_021204D8
#include "psz_ov011.h"

int CharCreate_AnimEvalScalarKeys(unsigned char *player, const CharCreateAnimScalarKey *keys,
                                  int key_count, int frame_fx)
{
    const CharCreateAnimScalarKey *last_key = (keys + key_count) - 1;
    const CharCreateAnimScalarKey *next_key;
    const CharCreateAnimScalarKey *prev_key;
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
        int weighted = (next_key->value - prev_key->value) * (frame_fx - (prev_frame << 12));
        return prev_key->value + weighted / ((next_key->frame - prev_frame) << 12);
    }
}
