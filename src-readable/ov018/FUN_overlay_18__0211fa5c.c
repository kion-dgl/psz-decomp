// FUN_overlay_18__0211fa5c - readable. matched: src/ov018/FUN_overlay_18__0211fa5c.c
/* Copy the fixed-point identity matrix tuple into the destination stack entry. */
#define OV_SELF_0211FA5C
#include "psz_ov018.h"

void WirelessMenu_AnimLoadIdentity(void *unused_player, WirelessMenuAnimMatrix *dst_mtx)
{
    WirelessMenuAnimMatrix ident = g_WirelessMenu_AnimIdentityMtx;
    dst_mtx->affine = ident.affine;
    dst_mtx->rot_basis = ident.rot_basis;
    dst_mtx->scale_basis = ident.scale_basis;
}
