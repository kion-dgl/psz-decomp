// FUN_overlay_15__02127f40 - readable. matched: src/ov015/FUN_overlay_15__02127f40.c
/* Look up a message string and patch a single ASCII digit character. */
#define OV_SELF_02127F40
#include "psz_ov015_a.h"

void *WifiPlayA_MsgTablePatchDigit(unsigned int *p,unsigned int index,int pos,unsigned int digit) {
    char *base=OV_PTR(char *, p[1]);
    unsigned int *offsets=OV_PTR(unsigned int *, p[0]);
    unsigned short *record=OV_PTR(unsigned short *, (base+offsets[(unsigned short)index]));
    if(pos>=0)record[pos]=digit+48;
    return record;
}
