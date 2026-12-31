// FUN_overlay_17__0211f288 - readable. matched: src/ov017/FUN_overlay_17__0211f288.c
/* Recursively evaluate a StorySprite node hierarchy at frame_fx and populate 160-byte GX quad packets. */
#define OV_SELF_0211F288
#include "psz_ov017.h"

unsigned char *StorySprite_EvalNodeTree(
    unsigned char *sprite,
    unsigned char *quad_out,
    StorySpriteNode *cur_node,
    unsigned char ***track_cursor,
    int frame_fx,
    unsigned int tint_rgba,
    int is_hidden)
{
    unsigned int parent_rgba_check = tint_rgba;
    int parent_hidden = is_hidden;
    int skip_draw;
    unsigned int parent_rgba = tint_rgba;
    int val_x, val_y, rot_angle, det_sign;
    unsigned char *anim_rec;
    int *mtx;

    do {
        if (cur_node->flags & 0x10)
            is_hidden = parent_hidden | OV_BOOL_TEST(cur_node->flags & 0x8000);
        else
            is_hidden = OV_BOOL_TEST(cur_node->flags & 0x8000);
        if (!is_hidden) {
            anim_rec = **track_cursor;
            if (OV_U16_AT(anim_rec, 24))
                is_hidden = StorySprite_EvalScalarKeys(sprite, OV_VPTR_AT(anim_rec, 72), OV_U16_AT(anim_rec, 24), frame_fx);
        }
        if (is_hidden && !cur_node->child) {
            OV_S32_AT(quad_out, 48) = 8192;
            OV_U32_AT(quad_out, 60) &= ~192U;
            ++*track_cursor;
            quad_out += 160;
            goto advance_sibling; /* note: matches hidden leaf fast-path without matrix push/pop */
        }
        skip_draw = is_hidden;
        StorySprite_PushMtx(sprite);
        mtx = OV17_S32PTR_AT(sprite, 0x384);
        switch (cur_node->flags & 0x300) {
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
        anim_rec = **track_cursor;
        val_x = OV17_U16_DEREF(anim_rec) ? StorySprite_EvalScalarKeys(sprite, OV_VPTR_AT(anim_rec, 48), OV17_U16_DEREF(anim_rec), frame_fx) : cur_node->pos_x;
        anim_rec = **track_cursor;
        val_y = OV_U16_AT(anim_rec, 4) ? StorySprite_EvalScalarKeys(sprite, OV_VPTR_AT(anim_rec, 52), OV_U16_AT(anim_rec, 4), frame_fx) : cur_node->pos_y;
        StorySprite_TranslateMtx(sprite, val_x, val_y);
        if (!(cur_node->flags & 2)) {
            mtx[0] = mtx[10];
            mtx[1] = mtx[11];
            mtx[2] = mtx[12];
            mtx[3] = mtx[13];
            mtx[6] = 4096;
            mtx[7] = 0;
            mtx[8] = 0;
            mtx[9] = 4096;
        }
        anim_rec = **track_cursor;
        if (OV_U16_AT(anim_rec, 16)) {
            rot_angle = StorySprite_EvalScalarKeys(sprite, OV_VPTR_AT(anim_rec, 64), OV_U16_AT(anim_rec, 16), frame_fx);
            rot_angle = OV_U16(OV_S32(OV_U32(rot_angle) << 16) / 360);
        } else
            rot_angle = cur_node->angle;
        if (rot_angle)
            StorySprite_RotateMtx(sprite, g_StoryEvent_FxSinCosTable[(rot_angle >> 4) * 2], g_StoryEvent_FxSinCosTable[(rot_angle >> 4) * 2 + 1]);
        switch (cur_node->flags & 0xc00) {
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
        anim_rec = **track_cursor;
        val_x = OV_U16_AT(anim_rec, 8) ? OV_U32(StorySprite_EvalScalarKeys(sprite, OV_VPTR_AT(anim_rec, 56), OV_U16_AT(anim_rec, 8), frame_fx)) << 7 : cur_node->scale_x;
        anim_rec = **track_cursor;
        val_y = OV_U16_AT(anim_rec, 12) ? OV_U32(StorySprite_EvalScalarKeys(sprite, OV_VPTR_AT(anim_rec, 60), OV_U16_AT(anim_rec, 12), frame_fx)) << 7 : cur_node->scale_y;
        StorySprite_ScaleMtx(sprite, val_x, val_y);
        det_sign = OV_U32(mtx[10]) * OV_U32(mtx[13]);
        if (!det_sign)
            skip_draw = 1;
        else {
            unsigned int cull_bits = 1;

            if (det_sign > 0)
                cull_bits = 2;
            OV_U32_AT(quad_out, 60) = (cull_bits << 6) | (OV_U32_AT(quad_out, 60) & ~192U);
        }
        anim_rec = **track_cursor;
        tint_rgba = OV_U16_AT(anim_rec, 20) ? StorySprite_EvalRgba8888Keys(sprite, OV_VPTR_AT(anim_rec, 68), OV_U16_AT(anim_rec, 20), frame_fx) : cur_node->color;
        if ((cur_node->flags & 8) && parent_rgba_check != ~0U) {
            if (tint_rgba == ~0U)
                tint_rgba = parent_rgba;
            else
                tint_rgba = StorySprite_MulRgba8888(sprite, parent_rgba, tint_rgba);
        }
        if (!(tint_rgba >> 27))
            skip_draw = 1;
        else {
            OV_U32_AT(quad_out, 60) = (OV_U32_AT(quad_out, 60) & 0xffe0ffff) | ((tint_rgba >> 27) << 16);
            OV_U32_AT(quad_out, 68) = OV_U32(OV_U16(((tint_rgba >> 19) & 31) | (((tint_rgba >> 11) & 31) << 5) | (((tint_rgba >> 3) & 31) << 10))) << 16;
        }
        if (!skip_draw) {
            anim_rec = **track_cursor;
            if (OV_U16_AT(anim_rec, 28))
                OV_S32_AT(quad_out, 76) = StorySprite_EvalRgb555Keys(sprite, OV_VPTR_AT(anim_rec, 76), OV_U16_AT(anim_rec, 28), frame_fx);
            anim_rec = **track_cursor;
            if (OV_U16_AT(anim_rec, 32))
                OV_S32_AT(quad_out, 100) = StorySprite_EvalRgb555Keys(sprite, OV_VPTR_AT(anim_rec, 80), OV_U16_AT(anim_rec, 32), frame_fx);
            anim_rec = **track_cursor;
            if (OV_U16_AT(anim_rec, 36))
                OV_S32_AT(quad_out, 120) = StorySprite_EvalRgb555Keys(sprite, OV_VPTR_AT(anim_rec, 84), OV_U16_AT(anim_rec, 36), frame_fx);
            anim_rec = **track_cursor;
            if (OV_U16_AT(anim_rec, 40))
                OV_S32_AT(quad_out, 140) = StorySprite_EvalRgb555Keys(sprite, OV_VPTR_AT(anim_rec, 88), OV_U16_AT(anim_rec, 40), frame_fx);
        }
        if (!skip_draw) {
            anim_rec = **track_cursor;
            if (OV_U16_AT(anim_rec, 44))
                StorySprite_EvalUvKeys(sprite, quad_out + 52, OV_VPTR_AT(anim_rec, 92), OV_U16_AT(anim_rec, 44), frame_fx);
        }
        OV_U32_AT(quad_out, 60) = (OV_U32_AT(sprite, 0x2bac) << 24) | (OV_U32_AT(quad_out, 60) & 0xc0ffffff);
        ++*track_cursor;
        if (skip_draw || (cur_node->flags & 1)) {
            OV_S32_AT(quad_out, 48) = 8192;
            OV_U32_AT(quad_out, 60) &= ~192U;
        } else {
            StorySprite_TranslateMtx(sprite, 0U - OV_U32(cur_node->pivot_x), 0U - OV_U32(cur_node->pivot_y));
            OV_S32_AT(quad_out, 4) = mtx[0] + (mtx[0] < 0 ? -1 : 0);
            OV_S32_AT(quad_out, 8) = mtx[1];
            OV_S32_AT(quad_out, 16) = mtx[2];
            OV_S32_AT(quad_out, 20) = mtx[3] + (mtx[3] < 0 ? -1 : 0);
            OV_S32_AT(quad_out, 40) = mtx[4] + (mtx[0] < 0 ? -1 : 0);
            OV_S32_AT(quad_out, 44) = mtx[5] + (mtx[3] < 0 ? -1 : 0);
            OV_S32_AT(quad_out, 48) = OV_S32_AT(sprite, 0x2ba8);
            if (cur_node->child)
                StorySprite_TranslateMtx(sprite, cur_node->pivot_x, cur_node->pivot_y);
        }
        quad_out += 160;
        if (cur_node->child)
            quad_out = StorySprite_EvalNodeTree(sprite, quad_out, cur_node->child, track_cursor, frame_fx, tint_rgba, is_hidden);
        OV_PTR_AT(unsigned char *, sprite, 0x384) -= 56;
    advance_sibling: /* note: loop join for hidden leaf fast-path */
        cur_node = cur_node->next;
    } while (cur_node);
    return quad_out;
}
