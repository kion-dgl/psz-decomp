// FUN_overlay_21__02199f24 - readable. matched: src/ov021/FUN_overlay_21__02199f24.c
/* Copy an eight-byte AI command record (four bytes and one word) in order. */
#define OV_SELF_02199F24
#include "psz_ov021.h"

void *BossOctoDiablo_CopyAiCommand(signed char *p,const signed char *record) { p[0]=record[0]; p[1]=record[1]; p[2]=record[2]; p[3]=record[3]; OV_U32_AT(p, 4)=*(const unsigned int *)(record+4); return p; }
