// FUN_overlay_11__021200a8 - readable. matched: src/ov011/FUN_overlay_11__021200a8.c
/* Push the animation matrix stack by duplicating the current 56-byte matrix entry. */
#define OV_SELF_021200A8
#include "psz_ov011.h"

void CharCreate_AnimPushMatrix(char *player)
{
    char *prev_mtx = OV_PTR_AT(char *, player, 0x384);
    OV_PTR_AT(char *, player, 0x384) = prev_mtx + 56;
    MI_CpuCopyFast(prev_mtx, OV_VPTR_AT(player, 0x384), 56);
}
