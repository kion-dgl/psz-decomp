// FUN_overlay_17__0211ee7c - readable. matched: src/ov017/FUN_overlay_17__0211ee7c.c
/* Sample a 16-bit signed scalar keyframe track at fixed-point frame_fx with loop/step/linear support. */
#define OV_SELF_0211EE7C
#include "psz_ov017.h"

int StorySprite_EvalScalarKeys(
    unsigned char *sprite,
    const StoryKeyScalar *track,
    int key_count,
    int frame_fx)
{
    const StoryKeyScalar *last_key = (track + key_count) - 1;
    const StoryKeyScalar *next_key;
    const StoryKeyScalar *prev_key;
    int last_frame = last_key->frame;

    if (frame_fx >= (last_frame << 12)) {
        if (OV_S32_AT(sprite, 0x2ba0) == 2) {
            int first_frame = track[0].frame;
            int loop_span = (last_frame - first_frame) << 12;

            frame_fx -= (last_frame << 12);
            if (frame_fx >= loop_span)
                frame_fx %= loop_span;
            frame_fx += (first_frame << 12);
        } else
            return last_key->value;
    }
    OV_S32_AT(sprite, 0x2ba4) = 1;
    if (frame_fx <= (track[0].frame << 12))
        return track[0].value;
    next_key = track + 1;
    while (frame_fx >= (next_key->frame << 12))
        next_key++;
    prev_key = next_key - 1;
    if (!prev_key->interp)
        return prev_key->value;
    {
        int prev_frame = prev_key->frame;
        int scaled_diff = (next_key->value - prev_key->value) * (frame_fx - (prev_frame << 12));

        return prev_key->value + scaled_diff / ((next_key->frame - prev_frame) << 12);
    }
}
