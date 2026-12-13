// FUN_overlay_17__0211ef20 - readable. matched: src/ov017/FUN_overlay_17__0211ef20.c
/* Sample an RGB555 vertex-color keyframe track at fixed-point frame_fx. */
#define OV_SELF_0211EF20
#include "psz_ov017.h"

unsigned short StorySprite_EvalRgb555Keys(
    unsigned char *sprite,
    const StoryKeyRgb555 *track,
    int key_count,
    int frame_fx)
{
    const StoryKeyRgb555 *last_key = (track + key_count) - 1;
    const StoryKeyRgb555 *next_key;
    const StoryKeyRgb555 *prev_key;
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

        return StorySprite_LerpRgb555(
            sprite,
            prev_key->value,
            next_key->value,
            frame_fx - (prev_frame << 12),
            (next_key->frame - prev_frame) << 12);
    }
}
