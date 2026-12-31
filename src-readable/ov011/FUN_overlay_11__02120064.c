// FUN_overlay_11__02120064 - readable. matched: src/ov011/FUN_overlay_11__02120064.c
/* Initialize a 2D-in-3D animation matrix stack entry to the identity affine, rotation, and scale matrices. */
#define OV_SELF_02120064
#include "psz_ov011.h"

void CharCreate_AnimInitMatrix(void *player_unused, CharCreateAnimMatrix *dst_mtx)
{
    CharCreateAnimMatrix ident = g_CharCreate_AnimIdentityMtx;
    dst_mtx->affine = ident.affine;
    dst_mtx->rot = ident.rot;
    dst_mtx->scale = ident.scale;
}
