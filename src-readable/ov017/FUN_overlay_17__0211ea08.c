// FUN_overlay_17__0211ea08 - readable. matched: src/ov017/FUN_overlay_17__0211ea08.c
/* Initialize a 56-byte StorySprite 2D transform matrix slot to the fixed-point identity matrix. */
#define OV_SELF_0211EA08
#include "psz_ov017.h"

void StorySprite_InitIdentityMtx(void *sprite, StorySpriteMtx *dst_mtx)
{
    StorySpriteMtx identity = g_StorySprite_IdentityMtx;

    dst_mtx->affine = identity.affine;
    dst_mtx->rot_part = identity.rot_part;
    dst_mtx->scale_part = identity.scale_part;
}
