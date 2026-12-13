// FUN_overlay_18__02120014 - readable. matched: src/ov018/FUN_overlay_18__02120014.c
/* Evaluate a packed RGBA8888 keyframe track at the given fixed-point frame time. */
#define OV_SELF_02120014
#include "psz_ov018.h"

unsigned int WirelessMenu_AnimEvalRgbaKey(unsigned char *player, const WirelessMenuAnimRgbaKey *keys,
                                          int key_count, int frame_fx)
{
    const WirelessMenuAnimRgbaKey *last_key = (keys + key_count) - 1;
    const WirelessMenuAnimRgbaKey *next_key;
    const WirelessMenuAnimRgbaKey *prev_key;
    int end_frame = last_key->frame;
    unsigned int from_rgba, to_rgba;
    int c0, c1, c2, c3, t0, t1, t2, t3;
    int prev_frame, numer, denom;
    if (frame_fx >= (end_frame << 12)) {
        if (OV_S32_AT(player, 11168) == 2) {
            int start_frame = keys[0].frame;
            int loop_span = (end_frame - start_frame) << 12;
            frame_fx -= (end_frame << 12);
            if (frame_fx >= loop_span)
                frame_fx %= loop_span;
            frame_fx += (start_frame << 12);
        } else
            return last_key->value;
    }
    OV_S32_AT(player, 11172) = 1;
    if (frame_fx <= (keys[0].frame << 12))
        return keys[0].value;
    next_key = keys + 1;
    while (frame_fx >= (next_key->frame << 12))
        next_key++;
    prev_key = next_key - 1;
    if (!prev_key->interp)
        return prev_key->value;
    from_rgba = prev_key->value;
    to_rgba = next_key->value;
    c0 = from_rgba & 0xff;
    c1 = (from_rgba >> 8) & 0xff;
    c2 = (from_rgba >> 16) & 0xff;
    c3 = from_rgba >> 24;
    t0 = to_rgba & 0xff;
    t1 = (to_rgba >> 8) & 0xff;
    t2 = (to_rgba >> 16) & 0xff;
    t3 = to_rgba >> 24;
    prev_frame = prev_key->frame;
    numer = frame_fx - (prev_frame << 12);
    denom = (next_key->frame - prev_frame) << 12;
    if (c0 != t0)
        c0 += (t0 - c0) * numer / denom;
    if (c1 != t1)
        c1 += (t1 - c1) * numer / denom;
    if (c2 != t2)
        c2 += (t2 - c2) * numer / denom;
    if (c3 != t3)
        c3 += (t3 - c3) * numer / denom;
    return (OV_U32(c3) << 24) | (OV_U32(c2) << 16) | (OV_U32(c1) << 8) | OV_U32(c0);
}
