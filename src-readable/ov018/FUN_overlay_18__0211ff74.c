// FUN_overlay_18__0211ff74 - readable. matched: src/ov018/FUN_overlay_18__0211ff74.c
/* Evaluate an RGB555 vertex-color keyframe track at the given fixed-point frame time. */
#define OV_SELF_0211FF74
#include "psz_ov018.h"

unsigned short WirelessMenu_AnimEvalRgb555Key(unsigned char *player, const WirelessMenuAnimRgbKey *keys,
                                              int key_count, int frame_fx)
{
    const WirelessMenuAnimRgbKey *last_key = (keys + key_count) - 1;
    const WirelessMenuAnimRgbKey *next_key;
    const WirelessMenuAnimRgbKey *prev_key;
    int end_frame = last_key->frame;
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
    {
        int prev_frame = prev_key->frame;
        return WirelessMenu_AnimLerpRgb555(player, prev_key->value, next_key->value,
                                           frame_fx - (prev_frame << 12),
                                           (next_key->frame - prev_frame) << 12);
    }
}
