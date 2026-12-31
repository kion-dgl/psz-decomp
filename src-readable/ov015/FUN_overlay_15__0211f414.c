// FUN_overlay_15__0211f414 - readable. matched: src/ov015/FUN_overlay_15__0211f414.c
/* Verify all bytes in a buffer are printable ASCII characters. */
#define OV_SELF_0211F414
#include "psz_ov015_a.h"

int WifiPlayA_IsPrintableAscii(const unsigned char *p,int count) {int i;for(i=0;i<count;i++){unsigned int value=*p++;if(value<32 || value>127)return -1;}return 0;}
