// FUN_overlay_11__02120780 - readable. matched: src/ov011/FUN_overlay_11__02120780.c
/* Evaluate a UV/texture keyframe track and write interpolated quad UVs into a GX command block. */
#define OV_SELF_02120780
#include "psz_ov011.h"

#pragma opt_common_subs off
void CharCreate_AnimEvalUvKeys(unsigned char *player, unsigned char *cmd_out,
                               const CharCreateAnimUvKey *keys, int key_count, int frame_fx)
{
    const CharCreateAnimUvKey *last_key = keys + key_count - 1;
    int end_frame = last_key->frame;
    int end_time = end_frame << 12;
    const CharCreateAnimUvKey *prev_key;
    int span_fx;
    unsigned short cur_u0;
    unsigned short cur_v0;
    unsigned short cur_u1;
    unsigned short cur_v1;

    if (frame_fx >= end_time) {
        if (OV_S32_AT(player, 0x2ba0) == 2) {
            int start_frame = keys->frame;
            int loop_span = (end_frame - start_frame) << 12;
            frame_fx -= end_time;
            if (frame_fx >= loop_span)
                frame_fx %= loop_span;
            frame_fx += start_frame << 12;
        } else {
            CharCreate_AnimApplyUvKey(player, cmd_out, last_key);
            return;
        }
    }
    OV_S32_AT(player, 0x2ba4) = 1;
    if (frame_fx <= (keys->frame << 12)) {
        CharCreate_AnimApplyUvKey(player, cmd_out, keys);
        return;
    }
    keys++;
    while (frame_fx >= (keys->frame << 12))
        keys++;
    prev_key = keys - 1;
    if (!prev_key->interp) {
        CharCreate_AnimApplyUvKey(player, cmd_out, prev_key);
        return;
    }
    {
        int elapsed_fx = frame_fx - (prev_key->frame << 12);
        span_fx = (keys->frame - prev_key->frame) << 12;
        {
            short base_v = prev_key->u0;
            cur_u0 = OV_U16(base_v + ((keys->u0 - base_v) * elapsed_fx) / span_fx);
        }
        {
            short base_v = prev_key->v0;
            cur_v0 = OV_U16(base_v + ((keys->v0 - base_v) * elapsed_fx) / span_fx);
        }
        {
            short base_v = prev_key->u1;
            cur_u1 = OV_U16(base_v + ((keys->u1 - base_v) * elapsed_fx) / span_fx);
        }
        {
            short base_v = prev_key->v1;
            cur_v1 = OV_U16(base_v + ((keys->v1 - base_v) * elapsed_fx) / span_fx);
        }
    }
    OV_U32_AT(cmd_out, 0) = prev_key->tex_param;
    OV_U32_AT(cmd_out, 4) = prev_key->pltt_base;
    OV_U32_AT(cmd_out, 28) = cur_u0 | (cur_v0 << 16);
    OV_U32_AT(cmd_out, 52) = cur_u0 | (cur_v1 << 16);
    OV_U32_AT(cmd_out, 72) = cur_u1 | (cur_v1 << 16);
    OV_U32_AT(cmd_out, 92) = cur_u1 | (cur_v0 << 16);
}
