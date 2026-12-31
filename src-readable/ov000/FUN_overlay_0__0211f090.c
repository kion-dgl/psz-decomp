// FUN_overlay_0__0211f090 - readable. matched: src/ov000/FUN_overlay_0__0211f090.c
/* Destroy both title sprite-slot arrays and the pair of embedded background resource holders. */
#define OV_SELF_0211F090
#define OV_BOOT_DTOR_RET_PTR
#include "psz_ov_boot.h"

void *TitleSeq_Dtor(unsigned char *seq)
{
    OvBoot_DestroyArray(seq + 1100, 22, 32, TitleSeq_SpriteSlotDtor);
    OvBoot_DestroyArray(seq + 108, 31, 32, TitleSeq_SpriteSlotDtor);
    OvBoot_DestroyArray(seq + 4, 2, 4, OvBoot_BgHolderDtor);
    return seq;
}
