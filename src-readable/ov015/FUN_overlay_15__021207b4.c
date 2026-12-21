// FUN_overlay_15__021207b4 - readable. matched: src/ov015/FUN_overlay_15__021207b4.c
/* Convert a 32-bit integer from network to host byte order. */
#define OV_SELF_021207B4
#include "psz_ov015_a.h"

unsigned int WifiPlayA_Ntohl(unsigned int v) {return ((v>>24)&255)|((v>>8)&0xff00)|((v<<8)&0xff0000)|((v<<24)&0xff000000);}
