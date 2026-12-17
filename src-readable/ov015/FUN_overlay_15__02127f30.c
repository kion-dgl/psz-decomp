// FUN_overlay_15__02127f30 - readable. matched: src/ov015/FUN_overlay_15__02127f30.c
/* Look up a UTF-16 message string by index from a message archive. */
#define OV_SELF_02127F30
#include "psz_ov015_a.h"

void *WifiPlayA_MsgTableGetString(void **self,unsigned int index) { return OV_PTR(char *, self[1])+(OV_PTR(unsigned int *, self[0]))[(unsigned short)index]; }
