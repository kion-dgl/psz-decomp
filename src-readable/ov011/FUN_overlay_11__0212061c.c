// FUN_overlay_11__0212061c - readable. matched: src/ov011/FUN_overlay_11__0212061c.c
/* Evaluate a 32-bit RGBA keyframe track at fixed-point frame time with per-channel linear interpolation. */
#define OV_SELF_0212061C
#include "psz_ov011.h"

unsigned int CharCreate_AnimEvalRgbaKeys(unsigned char *player, const CharCreateAnimRgbaKey *keys,
                                         int key_count, int frame_fx)
{
    const CharCreateAnimRgbaKey *last_key = (keys + key_count) - 1;
    const CharCreateAnimRgbaKey *next_key, *prev_key;
    int last_frame = last_key->frame;
    unsigned int src_rgba, dst_rgba;
    int src_c0, src_c1, src_c2, src_c3, dst_c0, dst_c1, dst_c2, dst_c3;
    int prev_frame, elapsed_fx, span_fx;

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

    src_rgba = prev_key->value;
    dst_rgba = next_key->value;
    src_c0 = src_rgba & 0xffu;
    src_c1 = (src_rgba >> 8) & 0xffu;
    src_c2 = (src_rgba >> 16) & 0xffu;
    src_c3 = src_rgba >> 24;
    dst_c0 = dst_rgba & 0xffu;
    dst_c1 = (dst_rgba >> 8) & 0xffu;
    dst_c2 = (dst_rgba >> 16) & 0xffu;
    dst_c3 = dst_rgba >> 24;
    prev_frame = prev_key->frame;
    elapsed_fx = frame_fx - (prev_frame << 12);
    span_fx = (next_key->frame - prev_frame) << 12;
    if (src_c0 != dst_c0)
        src_c0 += (dst_c0 - src_c0) * elapsed_fx / span_fx;
    if (src_c1 != dst_c1)
        src_c1 += (dst_c1 - src_c1) * elapsed_fx / span_fx;
    if (src_c2 != dst_c2)
        src_c2 += (dst_c2 - src_c2) * elapsed_fx / span_fx;
    if (src_c3 != dst_c3)
        src_c3 += (dst_c3 - src_c3) * elapsed_fx / span_fx;
    return (OV_U32(src_c3) << 24) | (OV_U32(src_c2) << 16) | (OV_U32(src_c1) << 8) | OV_U32(src_c0);
}
