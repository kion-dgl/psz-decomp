// FUN_overlay_11__021211b0 - readable. matched: src/ov011/FUN_overlay_11__021211b0.c
/* Relocate the loaded animation archive, initialize 64 GX quad slots, and bind the current clip. */
#define OV_SELF_021211B0
#include "psz_ov011.h"

void CharCreate_AnimBindArchive(char *player)
{
    char *archive_tbl;
    unsigned int clip_idx;

    CharCreate_AnimFixupArchive(player, OV_VPTR_AT(player, 904));
    CharCreate_AnimInitCmdSlots(player, player + 928, 64);
    archive_tbl = OV_PTR_AT(char *, player, 904);
    clip_idx = OV_U32_AT(player, 912);
    CharCreate_AnimCopyClipCmds(player, player + 928, OV_VPTR_AT(archive_tbl + 4u * clip_idx, 4));
    archive_tbl = OV_PTR_AT(char *, player, 904);
    clip_idx = OV_U32_AT(player, 912);
    OV_VPTR_AT(player, 908) = OV_VPTR_AT(archive_tbl + 4u * clip_idx, 4);
}
