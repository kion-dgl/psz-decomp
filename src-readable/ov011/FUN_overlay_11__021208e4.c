// FUN_overlay_11__021208e4 - readable. matched: src/ov011/FUN_overlay_11__021208e4.c
/* Recursively evaluate an animation node hierarchy, updating transforms, colors, UVs, and GX quad slots. */
#define OV_SELF_021208E4
#include "psz_ov011.h"

unsigned char *CharCreate_AnimEvalNode(unsigned char *player, unsigned char *cmd_out,
                                       CharCreateAnimNode *node, unsigned char ***track_cursor,
                                       int frame_fx, unsigned int color, int hidden)
{
    unsigned int parent_color = color;
    int parent_hidden = hidden;
    int skip_draw;
    unsigned int parent_color_mul = color;
    int val_x, val_y, rot_angle, scale_det;
    int *mtx;

    do {
        if (node->flags & 16u)
            hidden = parent_hidden | ((node->flags & CHARCREATE_ANIM_NODE_HIDDEN) != 0);
        else
            hidden = (node->flags & CHARCREATE_ANIM_NODE_HIDDEN) != 0;
        if (!hidden) {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 24))
                hidden = CharCreate_AnimEvalScalarKeys(player, OV_VPTR_AT(track, 72), OV_U16_AT(track, 24), frame_fx);
        }
        if (hidden && !node->child) {
            OV_S32_AT(cmd_out, 48) = CHARCREATE_ANIM_HIDDEN_Z;
            OV_U32_AT(cmd_out, 60) &= ~192u;
            cmd_out += 160;
            ++*track_cursor;
            /* note: early-sibling jump preserves exact loop-latch branch layout */
            goto next_sibling;
        }
        skip_draw = hidden;
        CharCreate_AnimPushMatrix(player);
        mtx = OV_PTR_AT(int *, player, 0x384);
        switch (node->flags & 0x300u) {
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
        {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 0))
                val_x = CharCreate_AnimEvalScalarKeys(player, OV_VPTR_AT(track, 48), OV_U16_AT(track, 0), frame_fx);
            else
                val_x = node->x;
        }
        {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 4))
                val_y = CharCreate_AnimEvalScalarKeys(player, OV_VPTR_AT(track, 52), OV_U16_AT(track, 4), frame_fx);
            else
                val_y = node->y;
        }
        CharCreate_AnimTranslate(player, val_x, val_y);
        if (!(node->flags & 2u)) {
            mtx[0] = mtx[10];
            mtx[1] = mtx[11];
            mtx[2] = mtx[12];
            mtx[3] = mtx[13];
            mtx[6] = 4096;
            mtx[7] = 0;
            mtx[8] = 0;
            mtx[9] = 4096;
        }
        {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 16)) {
                rot_angle = CharCreate_AnimEvalScalarKeys(player, OV_VPTR_AT(track, 64), OV_U16_AT(track, 16), frame_fx);
                rot_angle = OV_U16(OV_S32(OV_U32(rot_angle) << 16) / 360);
            } else
                rot_angle = node->angle;
        }
        if (rot_angle) {
            CharCreate_AnimRotate(player,
                                  g_CharCreate_SinCosTable[(rot_angle >> 4) * 2],
                                  g_CharCreate_SinCosTable[(rot_angle >> 4) * 2 + 1]);
        }
        switch (node->flags & 0xc00u) {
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
        {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 8))
                val_x = OV_S32(OV_U32(CharCreate_AnimEvalScalarKeys(player, OV_VPTR_AT(track, 56), OV_U16_AT(track, 8), frame_fx)) << 7);
            else
                val_x = node->scale_x;
        }
        {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 12))
                val_y = OV_S32(OV_U32(CharCreate_AnimEvalScalarKeys(player, OV_VPTR_AT(track, 60), OV_U16_AT(track, 12), frame_fx)) << 7);
            else
                val_y = node->scale_y;
        }
        CharCreate_AnimScale(player, val_x, val_y);
        scale_det = mtx[10] * mtx[13];
        if (!scale_det)
            skip_draw = 1;
        else {
            unsigned int cull_mode = 1;
            unsigned int cull_bits;
            if (scale_det > 0)
                cull_mode = 2;
            cull_bits = cull_mode << 6;
            OV_U32_AT(cmd_out, 60) = cull_bits | (OV_U32_AT(cmd_out, 60) & ~192u);
        }
        {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 20))
                color = CharCreate_AnimEvalRgbaKeys(player, OV_VPTR_AT(track, 68), OV_U16_AT(track, 20), frame_fx);
            else
                color = node->color;
        }
        if ((node->flags & 8u) && parent_color != ~0u) {
            if (color == ~0u)
                color = parent_color_mul;
            else
                color = CharCreate_AnimMulRgba(player, parent_color_mul, color);
        }
        if (!(color >> 27))
            skip_draw = 1;
        else {
            OV_U32_AT(cmd_out, 60) = ((color >> 27) << 16) | (OV_U32_AT(cmd_out, 60) & 0xffe0ffffu);
            OV_U32_AT(cmd_out, 68) = OV_U32(OV_U16(((color >> 19) & 31u) | (((color >> 11) & 31u) << 5) | (((color >> 3) & 31u) << 10))) << 16;
        }
        if (!skip_draw) {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 28))
                OV_S32_AT(cmd_out, 76) = CharCreate_AnimEvalRgb555Keys(player, OV_VPTR_AT(track, 76), OV_U16_AT(track, 28), frame_fx);
            track = **track_cursor;
            if (OV_U16_AT(track, 32))
                OV_S32_AT(cmd_out, 100) = CharCreate_AnimEvalRgb555Keys(player, OV_VPTR_AT(track, 80), OV_U16_AT(track, 32), frame_fx);
            track = **track_cursor;
            if (OV_U16_AT(track, 36))
                OV_S32_AT(cmd_out, 120) = CharCreate_AnimEvalRgb555Keys(player, OV_VPTR_AT(track, 84), OV_U16_AT(track, 36), frame_fx);
            track = **track_cursor;
            if (OV_U16_AT(track, 40))
                OV_S32_AT(cmd_out, 140) = CharCreate_AnimEvalRgb555Keys(player, OV_VPTR_AT(track, 88), OV_U16_AT(track, 40), frame_fx);
        }
        if (!skip_draw) {
            unsigned char *track = **track_cursor;
            if (OV_U16_AT(track, 44))
                CharCreate_AnimEvalUvKeys(player, cmd_out + 52, OV_VPTR_AT(track, 92), OV_U16_AT(track, 44), frame_fx);
        }
        OV_U32_AT(cmd_out, 60) = (OV_U32_AT(player, 0x2bac) << 24) | (OV_U32_AT(cmd_out, 60) & 0xc0ffffffu);
        ++*track_cursor;
        if (skip_draw || (node->flags & 1u)) {
            OV_S32_AT(cmd_out, 48) = CHARCREATE_ANIM_HIDDEN_Z;
            OV_U32_AT(cmd_out, 60) &= ~192u;
        } else {
            CharCreate_AnimTranslate(player, -node->pivot_x, -node->pivot_y);
            OV_S32_AT(cmd_out, 4) = mtx[0] + ((mtx[0] < 0) ? -1 : 0);
            OV_S32_AT(cmd_out, 8) = mtx[1];
            OV_S32_AT(cmd_out, 16) = mtx[2];
            OV_S32_AT(cmd_out, 20) = mtx[3] + ((mtx[3] < 0) ? -1 : 0);
            OV_S32_AT(cmd_out, 40) = mtx[4] + ((mtx[0] < 0) ? -1 : 0);
            OV_S32_AT(cmd_out, 44) = mtx[5] + ((mtx[3] < 0) ? -1 : 0);
            OV_S32_AT(cmd_out, 48) = OV_S32_AT(player, 0x2ba8);
            if (node->child)
                CharCreate_AnimTranslate(player, node->pivot_x, node->pivot_y);
        }
        cmd_out += 160;
        if (node->child)
            cmd_out = CharCreate_AnimEvalNode(player, cmd_out, node->child, track_cursor, frame_fx, color, hidden);
        OV_PTR_AT(unsigned char *, player, 0x384) -= 56;
    /* note: goto target for hidden leaf skip */
next_sibling:
        node = node->next;
    } while (node);
    return cmd_out;
}
