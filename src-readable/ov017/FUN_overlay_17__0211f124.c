// FUN_overlay_17__0211f124 - readable. matched: src/ov017/FUN_overlay_17__0211f124.c
/* Sample a UV/texture-frame keyframe track and write the resulting UV rect into a GX quad packet. */
#define OV_SELF_0211F124
#include "psz_ov017.h"

#pragma opt_common_subs off

void StorySprite_EvalUvKeys(
    int *sprite,
    unsigned int *quad_words,
    const StoryKeyUv *track,
    int key_count,
    int frame_fx)
{
    const StoryKeyUv *last_key = track + key_count - 1;
    int last_frame = last_key->frame;
    int end_fx = last_frame << 12;
    const StoryKeyUv *prev_key;

    if (frame_fx >= end_fx) {
        if (sprite[0x2ba0 / 4] == 2) {
            int first_frame = track->frame;
            int loop_span = (last_frame - first_frame) << 12;

            frame_fx -= end_fx;
            if (frame_fx >= loop_span)
                frame_fx %= loop_span;
            frame_fx += first_frame << 12;
        } else {
            StorySprite_ApplyUvKey(sprite, quad_words, last_key);
            return;
        }
    }
    sprite[0x2ba4 / 4] = 1;
    if (frame_fx <= (track->frame << 12)) {
        StorySprite_ApplyUvKey(sprite, quad_words, track);
        return;
    }
    track++;
    while (frame_fx >= (track->frame << 12))
        track++;
    prev_key = track - 1;
    if (!prev_key->interp) {
        StorySprite_ApplyUvKey(sprite, quad_words, prev_key);
        return;
    }
    {
        int prev_frame = prev_key->frame;
        int elapsed_fx = frame_fx - (prev_frame << 12);
        int span_fx = (track->frame - prev_frame) << 12;
        unsigned short cur_u0, cur_v0, cur_u1, cur_v1;
        short base_u0, base_v0, base_u1, base_v1;

        base_u0 = prev_key->u_min;
        cur_u0 = base_u0 + ((track->u_min - base_u0) * elapsed_fx) / span_fx;
        base_v0 = prev_key->v_min;
        cur_v0 = base_v0 + ((track->v_min - base_v0) * elapsed_fx) / span_fx;
        base_u1 = prev_key->u_max;
        cur_u1 = base_u1 + ((track->u_max - base_u1) * elapsed_fx) / span_fx;
        base_v1 = prev_key->v_max;
        cur_v1 = base_v1 + ((track->v_max - base_v1) * elapsed_fx) / span_fx;
        quad_words[0] = prev_key->tex_image_param;
        quad_words[1] = prev_key->pltt_base;
        quad_words[7] = cur_u0 | (OV_U32(cur_v0) << 16);
        quad_words[13] = cur_u0 | (OV_U32(cur_v1) << 16);
        quad_words[18] = cur_u1 | (OV_U32(cur_v1) << 16);
        quad_words[23] = cur_u1 | (OV_U32(cur_v0) << 16);
    }
}
