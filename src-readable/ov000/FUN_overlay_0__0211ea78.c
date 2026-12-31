// FUN_overlay_0__0211ea78 - readable. matched: src/ov000/FUN_overlay_0__0211ea78.c
/* Update the DS POWCNT1 display-swap bit (bit 15) with the requested screen assignment. */
#include "psz_ov_boot.h"

void TitleSeq_SetDisplaySwap(unsigned int swap_flag)
{
    OvVu16 *powcnt = OV_REG_POWCNT1;
    *powcnt = (*powcnt & 0xffff7fffU) | (swap_flag << 15);
}
