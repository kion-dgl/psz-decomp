// FUN_overlay_11__02122a38 - readable. matched: src/ov011/FUN_overlay_11__02122a38.c
/* Copy the 8 appearance bytes and Mag color byte from a draft record into a preview snapshot. */
#define OV_SELF_02122A38
#include "psz_ov011.h"

void CharCreate_AppearanceSnapshotCopy(unsigned char *dst_snap, const CharCreateDraft *draft)
{
    CharCreate_AppearanceCopyBytes8(dst_snap, draft->appearance);
    dst_snap[8] = draft->mag_and_pad[0];
}
