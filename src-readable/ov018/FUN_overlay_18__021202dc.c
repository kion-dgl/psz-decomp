// FUN_overlay_18__021202dc - readable. matched: src/ov018/FUN_overlay_18__021202dc.c
/* Recursively evaluate an animation node hierarchy and populate GX quad command records. */
#define OV_SELF_021202DC
#include "psz_ov018.h"

unsigned char *WirelessMenu_AnimEvalNodeTree(unsigned char *player, unsigned char *out_cmd,
                                             WirelessMenuAnimNode *node, unsigned char ***track_cursor,
                                             int frame_fx, unsigned int inherited_color, int inherited_hidden)
{
    unsigned int orig_color = inherited_color;
    int orig_hidden = inherited_hidden;
    int skip_draw;
    unsigned int orig_color_mul = inherited_color;
    int pos_x, pos_y, rot_angle, det_scale;
    unsigned char *track;
    int *mtx;
    do {
        if (node->flags & 16)
            inherited_hidden = orig_hidden | ((node->flags & 0x8000) != 0);
        else
            inherited_hidden = (node->flags & 0x8000) != 0;
        if (!inherited_hidden) {
            track = **track_cursor;
            if (OV_U16_AT(track, 24))
                inherited_hidden = WirelessMenu_AnimEvalScalarKey(player, OV_VPTR_AT(track, 72),
                                                                  OV_U16_AT(track, 24), frame_fx);
        }
        if (inherited_hidden && !node->child) {
            OV_S32_AT(out_cmd, 48) = 8192;
            OV_U32_AT(out_cmd, 60) &= ~192u;
            ++*track_cursor;
            out_cmd += 160;
        } else {
            skip_draw = inherited_hidden;
            WirelessMenu_AnimPushMatrix(player);
            mtx = OV_PTR_AT(int *, player, 900);
            switch (node->flags & 0x300) {
            case 0:
                mtx[4] = 0;
                mtx[5] = 0;
                break;
            case 0x100:
                mtx[5] = 0;
                break;
            case 0x200:
                mtx[4] = 0;
                break;
            }
            track = **track_cursor;
            pos_x = OV_U16_AT(track, 0)
                ? WirelessMenu_AnimEvalScalarKey(player, OV_VPTR_AT(track, 48), OV_U16_AT(track, 0), frame_fx)
                : node->x;
            track = **track_cursor;
            pos_y = OV_U16_AT(track, 4)
                ? WirelessMenu_AnimEvalScalarKey(player, OV_VPTR_AT(track, 52), OV_U16_AT(track, 4), frame_fx)
                : node->y;
            WirelessMenu_AnimTranslate(player, pos_x, pos_y);
            if (!(node->flags & 2)) {
                mtx[0] = mtx[10];
                mtx[1] = mtx[11];
                mtx[2] = mtx[12];
                mtx[3] = mtx[13];
                mtx[6] = 4096;
                mtx[7] = 0;
                mtx[8] = 0;
                mtx[9] = 4096;
            }
            track = **track_cursor;
            if (OV_U16_AT(track, 16)) {
                rot_angle = WirelessMenu_AnimEvalScalarKey(player, OV_VPTR_AT(track, 64),
                                                           OV_U16_AT(track, 16), frame_fx);
                rot_angle = OV_U16(OV_INT(OV_U32(rot_angle) << 16) / 360);
            } else
                rot_angle = node->angle;
            if (rot_angle)
                WirelessMenu_AnimRotate(player, g_WirelessMenu_SinCosTable[(rot_angle >> 4) * 2],
                                        g_WirelessMenu_SinCosTable[(rot_angle >> 4) * 2 + 1]);
            switch (node->flags & 0xc00) {
            case 0:
                mtx[0] = mtx[6];
                mtx[1] = mtx[7];
                mtx[2] = mtx[8];
                mtx[3] = mtx[9];
                mtx[10] = 4096;
                mtx[11] = 0;
                mtx[12] = 0;
                mtx[13] = 4096;
                break;
            case 0x400:
                mtx[2] = mtx[8];
                mtx[3] = mtx[9];
                mtx[13] = 4096;
                break;
            case 0x800:
                mtx[0] = mtx[6];
                mtx[1] = mtx[7];
                mtx[10] = 4096;
                break;
            }
            track = **track_cursor;
            pos_x = OV_U16_AT(track, 8)
                ? OV_U32(WirelessMenu_AnimEvalScalarKey(player, OV_VPTR_AT(track, 56), OV_U16_AT(track, 8), frame_fx)) << 7
                : node->sx;
            track = **track_cursor;
            pos_y = OV_U16_AT(track, 12)
                ? OV_U32(WirelessMenu_AnimEvalScalarKey(player, OV_VPTR_AT(track, 60), OV_U16_AT(track, 12), frame_fx)) << 7
                : node->sy;
            WirelessMenu_AnimScale(player, pos_x, pos_y);
            det_scale = OV_U32(mtx[10]) * OV_U32(mtx[13]);
            if (!det_scale)
                skip_draw = 1;
            else {
                unsigned int cull_bits = 1;
                if (det_scale > 0)
                    cull_bits = 2;
                OV_U32_AT(out_cmd, 60) = (cull_bits << 6) | (OV_U32_AT(out_cmd, 60) & ~192u);
            }
            track = **track_cursor;
            inherited_color = OV_U16_AT(track, 20)
                ? WirelessMenu_AnimEvalRgbaKey(player, OV_VPTR_AT(track, 68), OV_U16_AT(track, 20), frame_fx)
                : node->color;
            if ((node->flags & 8) && orig_color != ~0u) {
                if (inherited_color == ~0u)
                    inherited_color = orig_color_mul;
                else
                    inherited_color = WirelessMenu_AnimMulRgba(player, orig_color_mul, inherited_color);
            }
            if (!(inherited_color >> 27))
                skip_draw = 1;
            else {
                OV_U32_AT(out_cmd, 60) = (OV_U32_AT(out_cmd, 60) & 0xffe0ffff) | ((inherited_color >> 27) << 16);
                OV_U32_AT(out_cmd, 68) = OV_U32(OV_U16(((inherited_color >> 19) & 31)
                    | (((inherited_color >> 11) & 31) << 5)
                    | (((inherited_color >> 3) & 31) << 10))) << 16;
            }
            if (!skip_draw) {
                track = **track_cursor;
                if (OV_U16_AT(track, 28))
                    OV_S32_AT(out_cmd, 76) = WirelessMenu_AnimEvalRgb555Key(player, OV_VPTR_AT(track, 76), OV_U16_AT(track, 28), frame_fx);
                track = **track_cursor;
                if (OV_U16_AT(track, 32))
                    OV_S32_AT(out_cmd, 100) = WirelessMenu_AnimEvalRgb555Key(player, OV_VPTR_AT(track, 80), OV_U16_AT(track, 32), frame_fx);
                track = **track_cursor;
                if (OV_U16_AT(track, 36))
                    OV_S32_AT(out_cmd, 120) = WirelessMenu_AnimEvalRgb555Key(player, OV_VPTR_AT(track, 84), OV_U16_AT(track, 36), frame_fx);
                track = **track_cursor;
                if (OV_U16_AT(track, 40))
                    OV_S32_AT(out_cmd, 140) = WirelessMenu_AnimEvalRgb555Key(player, OV_VPTR_AT(track, 88), OV_U16_AT(track, 40), frame_fx);
            }
            if (!skip_draw) {
                track = **track_cursor;
                if (OV_U16_AT(track, 44))
                    WirelessMenu_AnimEvalUvKey(player, out_cmd + 52, OV_VPTR_AT(track, 92), OV_U16_AT(track, 44), frame_fx);
            }
            OV_U32_AT(out_cmd, 60) = (OV_U32_AT(player, 11180) << 24) | (OV_U32_AT(out_cmd, 60) & 0xc0ffffff);
            ++*track_cursor;
            if (skip_draw || (node->flags & 1)) {
                OV_S32_AT(out_cmd, 48) = 8192;
                OV_U32_AT(out_cmd, 60) &= ~192u;
            } else {
                WirelessMenu_AnimTranslate(player, -node->px, -node->py);
                OV_S32_AT(out_cmd, 4) = mtx[0] + ((mtx[0] < 0) ? -1 : 0);
                OV_S32_AT(out_cmd, 8) = mtx[1];
                OV_S32_AT(out_cmd, 16) = mtx[2];
                OV_S32_AT(out_cmd, 20) = mtx[3] + ((mtx[3] < 0) ? -1 : 0);
                OV_S32_AT(out_cmd, 40) = mtx[4] + ((mtx[0] < 0) ? -1 : 0);
                OV_S32_AT(out_cmd, 44) = mtx[5] + ((mtx[3] < 0) ? -1 : 0);
                OV_S32_AT(out_cmd, 48) = OV_S32_AT(player, 11176);
                if (node->child)
                    WirelessMenu_AnimTranslate(player, node->px, node->py);
            }
            out_cmd += 160;
            if (node->child)
                out_cmd = OV_U8PTR(WirelessMenu_AnimEvalNodeTree(player, out_cmd, node->child, track_cursor,
                                                                 frame_fx, inherited_color, inherited_hidden));
            OV_PTR_AT(unsigned char *, player, 900) -= 56;
        }
        node = node->next;
    } while (node);
    return out_cmd;
}
