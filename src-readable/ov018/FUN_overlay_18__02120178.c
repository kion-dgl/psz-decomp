// FUN_overlay_18__02120178 - readable. matched: src/ov018/FUN_overlay_18__02120178.c
/* Evaluate a texture UV-rectangle keyframe track and emit interpolated quad UVs. */
#define OV_SELF_02120178
#include "psz_ov018.h"

#pragma opt_common_subs off

void WirelessMenu_AnimEvalUvKey(int *player, unsigned int *out_cmd, const WirelessMenuAnimUvKey *keys,
                                int key_count, int frame_fx)
{
    const WirelessMenuAnimUvKey *last_key = keys + key_count - 1;
    int end_frame = last_key->time;
    int end_fx = end_frame << 12;
    const WirelessMenuAnimUvKey *prev_key;
    if (frame_fx >= end_fx) {
        if (player[2792] == 2) {
            int first_frame = keys->time;
            int span_fx = (end_frame - first_frame) << 12;
            frame_fx -= end_fx;
            if (frame_fx >= span_fx)
                frame_fx %= span_fx;
            frame_fx += first_frame << 12;
        } else {
            WirelessMenu_AnimWriteUvQuad(player, out_cmd, last_key);
            return;
        }
    }
    player[2793] = 1;
    if (frame_fx <= (keys->time << 12)) {
        WirelessMenu_AnimWriteUvQuad(player, out_cmd, keys);
        return;
    }
    keys++;
    while (frame_fx >= (keys->time << 12))
        keys++;
    prev_key = keys - 1;
    if (!prev_key->interp) {
        WirelessMenu_AnimWriteUvQuad(player, out_cmd, prev_key);
        return;
    }
    {
        int start_frame = prev_key->time;
        int elapsed_fx = frame_fx - (start_frame << 12);
        int span_fx = (keys->time - start_frame) << 12;
        unsigned short u0_val, v0_val, u1_val, v1_val;
        short base_u0, base_v0, base_u1, base_v1;
        base_u0 = prev_key->u0;
        u0_val = base_u0 + ((keys->u0 - base_u0) * elapsed_fx) / span_fx;
        base_v0 = prev_key->v0;
        v0_val = base_v0 + ((keys->v0 - base_v0) * elapsed_fx) / span_fx;
        base_u1 = prev_key->u1;
        u1_val = base_u1 + ((keys->u1 - base_u1) * elapsed_fx) / span_fx;
        base_v1 = prev_key->v1;
        v1_val = base_v1 + ((keys->v1 - base_v1) * elapsed_fx) / span_fx;
        out_cmd[0] = prev_key->tex_param;
        out_cmd[1] = prev_key->pltt_base;
        out_cmd[7] = u0_val | (OV_U32(v0_val) << 16);
        out_cmd[13] = u0_val | (OV_U32(v1_val) << 16);
        out_cmd[18] = u1_val | (OV_U32(v1_val) << 16);
        out_cmd[23] = u1_val | (OV_U32(v0_val) << 16);
    }
}
